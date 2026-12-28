// library.h -- what the game uses of other people's libraries, and our own macros
//
// Written by hand. Sony's functions have no recorded prototypes, and no header of theirs was at hand. Theirs are written from general knowledge of the
// libraries, with the types of types.h. The calls confirm how many parameters there are and which are floats, nothing more. Add a function here when a
// new one turns up.

#ifndef HH_LIBRARY_H
#define HH_LIBRARY_H

#include "types.h"

#ifndef NULL
#define NULL 0
#endif

// Functions with a variable number of parameters: what the compiler's stdarg.h has
#define va_start(ap, last) __builtin_stdarg_start(ap, last)
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#define va_end(ap) __builtin_va_end(ap)

// C library (newlib)
int printf(const char *format, ...);
int sprintf(char *str, const char *format, ...);
int vsprintf(char *str, const char *format, va_list ap);
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
size_t strlen(const char *s);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
char *strstr(const char *s, const char *find);
char *strupr(char *a);
char *strlwr(char *a);
int atoi(const char *s);
int abs(int x);
#define RAND_MAX 0x7FFFFFFF
int rand(void);
void srand(unsigned int seed);
void *malloc(size_t nbytes);
void *memalign(size_t align, size_t nbytes);
void free(void *aptr);
void qsort(void *base, size_t n, size_t size, int (*compare)(const void *, const void *));
void abort(void);
void exit(int status);

// Mathematics (newlib)
float sinf(float x);
float cosf(float x);
float tanf(float x);
float asinf(float x);
float acosf(float x);
float atan2f(float y, float x);
float sqrtf(float x);
float fmodf(float x, float y);
float powf(float x, float y);
double cos(double x);
double atan2(double y, double x);
double sqrt(double x);
double pow(double x, double y);
#define M_PI 3.14159265358979323846

// Sony: kernel
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
int AddDmacHandler(int channel, int (*handler)(int), int next);
int RemoveDmacHandler(int channel, int id);
int EnableDmac(int channel);
int DisableDmac(int channel);
int DIntr(void);
int EIntr(void);
extern void *_gp;                       // the linker's: where the small variables are
int CreateThread(struct ThreadParam *param);
int DeleteThread(int id);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int ChangeThreadPriority(int id, int priority);
int RotateThreadReadyQueue(int priority);
int GetThreadId(void);
int CreateSema(struct SemaParam *param);
int DeleteSema(int id);
int SignalSema(int id);
int iSignalSema(int id);
int WaitSema(int id);
void FlushCache(int operation);

// ... the numbers of interrupts and of the channels of the DMA controller, with the names of its eekernel.h
#define INTC_VBLANK_S 2
#define DMAC_VIF0 0
#define DMAC_VIF1 1
#define DMAC_GIF 2
#define DMAC_FROM_IPU 3
#define DMAC_TO_IPU 4
#define DMAC_FROM_SPR 8
#define DMAC_TO_SPR 9
#define WRITEBACK_DCACHE 0

// Sony: files, and the serial interface to the I/O processor
#define SCE_RDONLY 0x0001
#define SCE_WRONLY 0x0002
#define SCE_CREAT 0x0200
#define SCE_TRUNC 0x0400
#define SCE_SEEK_SET 0
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2
#define SIF_RPCM_NOWAIT 0x01
int sceOpen(const char *name, int flags, ...);
int sceClose(int fd);
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void *buf, int size);
int sceWrite(int fd, const void *buf, int size);
int sceFsReset(void);
void sceSifInitRpc(unsigned int mode);
int sceSifBindRpc(sceSifClientData *client, unsigned int id, unsigned int mode);
int sceSifCallRpc(sceSifClientData *client, unsigned int function, unsigned int mode, void *send, int ssize, void *receive, int rsize, sceSifEndFunc end, void *end_param);
int sceSifCheckStatRpc(sceSifRpcData *cd);
unsigned int sceSifSetDma(sceSifDmaData *data, int n);
int sceSifDmaStat(unsigned int id);
int sceSifLoadFileReset(void);
int sceSifLoadModule(const char *name, int args, const char *argp);
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
int sceSifInitIopHeap(void);
void *sceSifAllocIopHeap(unsigned int size);
int sceSifFreeIopHeap(void *addr);
void *sceSifAllocSysMemory(int type, unsigned int size, void *addr);

// Sony: the disc
#define SCECdINIT 0                     // sceCdInit()
#define SCECdCD 1                       // sceCdMmode()
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
int sceCdSync(int mode);
int sceCdGetError(void);
int sceCdReadClock(sceCdCLOCK *clock);
int sceCdReadChain(void *tag, sceCdRMode *mode);
int sceCdStInit(unsigned int bufmax, unsigned int bankmax, unsigned int iop_bufaddr);
int sceCdStStart(unsigned int lbn, sceCdRMode *mode);
int sceCdStStop(void);
int sceCdStRead(unsigned int sectors, unsigned int *buf, unsigned int mode, unsigned int *err);

// Sony: controllers, memory cards, sound
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, u_long128 *addr);
int scePadPortClose(int port, int slot);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadRead(int port, int slot, unsigned char *rdata);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int scePadSetActAlign(int port, int slot, const unsigned char *data);
int scePadSetActDirect(int port, int slot, const unsigned char *data);
int sceMcInit(void);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table);
int sceMcChdir(int port, int slot, const char *name, char *pwd);
int sceMcFormat(int port, int slot);
int sceMcUnformat(int port, int slot);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int whence);
int sceMcRead(int fd, void *buf, int size);
int sceMcWrite(int fd, const void *buf, int size);
int sceMcFlush(int fd);
int sceMcDelete(int port, int slot, const char *name);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcRename(int port, int slot, const char *from, const char *to);
int sceMcSetFileInfo(int port, int slot, const char *name, const char *info, unsigned int valid);
int sceMcGetEntSpace(int port, int slot, const char *path);
int sceMcSync(int mode, int *cmd, int *result);
#define sceMcExecIdle (-1)              // what sceMcSync() returns: nothing was asked for
#define sceMcExecRun 0                  // the command isn't finished yet
#define sceMcExecFinish 1
#define sceMcFuncNoCardInfo 1           // what it hands over as the command
#define sceMcFuncNoOpen 2
#define sceMcFuncNoClose 3
#define sceMcFuncNoSeek 4
#define sceMcFuncNoRead 5
#define sceMcFuncNoWrite 6
#define sceMcFuncNoFlush 10
#define sceMcFuncNoMkdir 11
#define sceMcFuncNoChDir 12
#define sceMcFuncNoGetDir 13
#define sceMcFuncNoFileInfo 14
#define sceMcFuncNoDelete 15
#define sceMcFuncNoFormat 16
#define sceMcFuncNoUnformat 17
#define sceMcFuncNoGetEntSpace 18
#define sceMcFuncNoRename 19
#define sceMcFuncNoChgPrior 20
#define sceMcResSucceed 0               // and as the result; from 0 on also a number of bytes or files
#define sceMcResChangedCard (-1)        // another card than at the last call
#define sceMcResNoFormat (-2)           // the card isn't formatted
#define sceMcResFullDevice (-3)
#define sceMcResNoEntry (-4)            // there is no such file; of sceMcMkdir(): the directory is there already
int sceSdRemoteInit(void);
int sceSdRemote(int mode, ...);
#define rSdInit 0x8000                  // what sceSdRemote() is asked for
#define rSdSetParam 0x8010
#define rSdSetAddr 0x8050
#define rSdSetCoreAttr 0x8070
#define rSdVoiceTrans 0x80D0            // copies into the memory of the sound chip
#define rSdBlockTrans 0x80E0            // plays a buffer of the I/O processor
#define rSdBlockTransStatus 0x8100      // where in it the sound chip is
#define rSdSetEffectAttr 0x8130
#define SD_INIT_COLD 0
#define SD_P_MVOLL 0x980                // rSdSetParam: the volume of all, left and right
#define SD_P_MVOLR 0xA80
#define SD_P_EVOLL 0xB80                // that of the reverb
#define SD_P_EVOLR 0xC80
#define SD_P_BVOLL 0xF80                // that of the sound from a buffer, rSdBlockTrans
#define SD_P_BVOLR 0x1080
#define SD_A_EEA 0x1D00                 // rSdSetAddr: the end of the reverb's memory
#define SD_C_EFFECT_ENABLE 0x02         // rSdSetCoreAttr: whether the reverb may write into its memory
#define SD_REV_MODE_HALL 5              // rSdSetEffectAttr: the kind of reverb
#define SD_REV_MODE_CLEAR_WA 0x100      // clears its memory
#define SD_TRANS_BY_DMA 0               // rSdVoiceTrans, rSdBlockTrans: how
#define SD_TRANS_MODE_WRITE 0
#define SD_TRANS_MODE_STOP 2
#define SD_TRANS_MODE_WRITE_FROM 3      // beginning somewhere in the buffer
#define SD_BLOCK_LOOP 0x10              // again and again

// Sony: the buttons of a pad, a bit for each
#define SCE_PADL2 0x0001
#define SCE_PADR2 0x0002
#define SCE_PADL1 0x0004
#define SCE_PADR1 0x0008
#define SCE_PADRup 0x0010       // triangle
#define SCE_PADRright 0x0020    // circle
#define SCE_PADRdown 0x0040     // cross
#define SCE_PADRleft 0x0080     // square
#define SCE_PADselect 0x0100
#define SCE_PADstart 0x0800
#define SCE_PADLup 0x1000
#define SCE_PADLright 0x2000
#define SCE_PADLdown 0x4000
#define SCE_PADLleft 0x8000

// Sony: what scePadGetState() and scePadGetReqState() return, and what scePadInfoMode() is asked for
#define scePadStateDiscon 0
#define scePadStateFindCTP1 2
#define scePadStateStable 6
#define scePadReqStateComplete 0
#define scePadReqStateFaild 1
#define InfoModeCurID 1
#define InfoModeCurExID 2

// Sony: DMA, vector units and the graphics synthesizer
int sceDmaReset(int mode);
sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env);
sceDmaChan *sceDmaGetChan(int id);
void sceDmaSend(sceDmaChan *d, void *tag);
int sceVpu0Reset(void);
void sceGsResetPath(void);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSyncV(int mode);
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuff(sceGsDBuff *db, int id);
void sceGsSetDefDBuffDc(sceGsDBuffDc *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuffDc(sceGsDBuffDc *dp, int id);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsPutDrawEnv(sceGifTag *giftag);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
int sceGsSetHalfOffset2(sceGsDrawEnv2 *draw, short centerx, short centery, short halfoff);
int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int z);
int sceGsSetDefAlphaEnv(sceGsAlphaEnv *alpha, short pabe);
int sceGsSetDefTexEnv(sceGsTexEnv *tex, int flush, short tbp0, short tbw, short psm, short w, short h, short tfx, short cbp, short cpsm, short cld, short filter);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, u_long128 *srcaddr);
int sceGsSetDefStoreImage(sceGsStoreImage *sp, short sbp, short sbw, short spsm, short x, short y, short w, short h);
int sceGsExecStoreImage(sceGsStoreImage *sp, u_long128 *dstaddr);
void sceGifPkInit(sceGifPacket *packet, u_long128 *base);
void sceGifPkReset(sceGifPacket *packet);
void sceGifPkTerminate(sceGifPacket *packet);
void sceGifPkCnt(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
void sceGifPkRef(sceGifPacket *packet, void *addr, unsigned int size, unsigned int opt1, unsigned int opt2, unsigned int flag);
void sceGifPkEnd(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
void sceGifPkOpenGifTag(sceGifPacket *packet, u_long128 giftag);
void sceGifPkCloseGifTag(sceGifPacket *packet);
void sceGifPkAddGsAD(sceGifPacket *packet, unsigned int addr, unsigned long data);
u_long *sceGifPkReserve(sceGifPacket *packet, unsigned int count);

// Sony: vectors and matrices
void sceVu0CopyVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1);
void sceVu0CopyVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1);
void sceVu0AddVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);
void sceVu0SubVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);
void sceVu0MulVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);
void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float t);
void sceVu0ScaleVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float scale);
void sceVu0DivVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float q);
void sceVu0InterVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, float r);
float sceVu0InnerProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1);
void sceVu0OuterProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);
void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1);
void sceVu0FTOI4Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1);
int sceVu0ClipScreen(sceVu0FVECTOR v);
void sceVu0UnitMatrix(sceVu0FMATRIX m);
void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);
void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);
void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1);
void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);
void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot);
void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);
void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);
void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2);
void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a);
void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode);

// Sony: films
void sceIpuInit(void);
int sceIpuSync(int mode, unsigned short timeout);
void sceIpuStopDMA(sceIpuDmaEnv *env);
void sceIpuRestartDMA(sceIpuDmaEnv *env);
int sceMpegInit(void);
int sceMpegCreate(sceMpeg *mp, u_char *work, int size);
int sceMpegDelete(sceMpeg *mp);
int sceMpegReset(sceMpeg *mp);
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, sceMpegCbType type, sceMpegCallback callback, void *anyData);
sceMpegCallback sceMpegAddStrCallback(sceMpeg *mp, sceMpegStrType type, int ch, sceMpegCallback callback, void *anyData);
void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb);
int sceMpegGetPicture(sceMpeg *mp, sceIpuRGB32 *rgb32, int mbcount);
int sceMpegIsEnd(sceMpeg *mp);
int sceMpegIsRefBuffEmpty(sceMpeg *mp);
int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *top, int ring_size);

// Sony: the macros of its headers for packets. The code only shows the numbers that they give
// The tags of packets for the graphics synthesizer
#define SCE_GIF_IMAGE 2
#define SCE_GIF_PACKED 0
#define SCE_GIF_REGLIST 1
#define SCE_GIF_PACKED_AD 0x0E
#define SCE_GIF_PACKED_NOP 0x0F
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u_long) (nloop) | ((u_long) (eop) << 15) | ((u_long) (pre) << 46) | ((u_long) (prim) << 47) | ((u_long) (flg) << 58) \
            | ((u_long) (nreg) << 60))

// The values of its registers
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((u_long) (a) | ((u_long) (b) << 2) | ((u_long) (c) << 4) | ((u_long) (d) << 6) | ((u_long) (fix) << 32))
#define SCE_GS_SET_BGCOLOR(r, g, b) ((u_long) (r) | ((u_long) (g) << 8) | ((u_long) (b) << 16))
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long) (sbp) | ((u_long) (sbw) << 16) | ((u_long) (spsm) << 24) | ((u_long) (dbp) << 32) | ((u_long) (dbw) << 48) \
            | ((u_long) (dpsm) << 56))
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u_long) (wms) | ((u_long) (wmt) << 2) | ((u_long) (minu) << 4) | ((u_long) (maxu) << 14) | ((u_long) (minv) << 24) \
            | ((u_long) (maxv) << 34))
#define SCE_GS_SET_DIMX(dm00, dm01, dm02, dm03, dm10, dm11, dm12, dm13, dm20, dm21, dm22, dm23, dm30, dm31, dm32, dm33) \
    ((u_long) (dm00) | ((u_long) (dm01) << 4) | ((u_long) (dm02) << 8) | ((u_long) (dm03) << 12) \
            | ((u_long) (dm10) << 16) | ((u_long) (dm11) << 20) | ((u_long) (dm12) << 24) | ((u_long) (dm13) << 28) \
            | ((u_long) (dm20) << 32) | ((u_long) (dm21) << 36) | ((u_long) (dm22) << 40) | ((u_long) (dm23) << 44) \
            | ((u_long) (dm30) << 48) | ((u_long) (dm31) << 52) | ((u_long) (dm32) << 56) | ((u_long) (dm33) << 60))
#define SCE_GS_SET_DISPFB(fbp, fbw, psm, dbx, dby) \
    ((u_long) (fbp) | ((u_long) (fbw) << 9) | ((u_long) (psm) << 15) | ((u_long) (dbx) << 32) | ((u_long) (dby) << 43))
#define SCE_GS_SET_DISPLAY(dx, dy, magh, magv, dw, dh) \
    ((u_long) (dx) | ((u_long) (dy) << 12) | ((u_long) (magh) << 23) | ((u_long) (magv) << 27) | ((u_long) (dw) << 32) | ((u_long) (dh) << 44))
#define SCE_GS_SET_FOGCOL(r, g, b) ((u_long) (r) | ((u_long) (g) << 8) | ((u_long) (b) << 16))
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmask) \
    ((u_long) (fbp) | ((u_long) (fbw) << 16) | ((u_long) (psm) << 24) | ((u_long) (fbmask) << 32))
#define SCE_GS_SET_MIPTBP1(tbp1, tbw1, tbp2, tbw2, tbp3, tbw3) \
    ((u_long) (tbp1) | ((u_long) (tbw1) << 14) | ((u_long) (tbp2) << 20) | ((u_long) (tbw2) << 34) | ((u_long) (tbp3) << 40) | ((u_long) (tbw3) << 54))
#define SCE_GS_SET_PMODE(en1, en2, crtmd, mmod, amod, slbg, alp) \
    ((u_long) (en1) | ((u_long) (en2) << 1) | ((u_long) (crtmd) << 2) | ((u_long) (mmod) << 5) | ((u_long) (amod) << 6) \
            | ((u_long) (slbg) << 7) | ((u_long) (alp) << 8))
#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u_long) (prim) | ((u_long) (iip) << 3) | ((u_long) (tme) << 4) | ((u_long) (fge) << 5) | ((u_long) (abe) << 6) \
            | ((u_long) (aa1) << 7) | ((u_long) (fst) << 8) | ((u_long) (ctxt) << 9) | ((u_long) (fix) << 10))
#define SCE_GS_SET_PRMODECONT(ac) ((u_long) (ac))
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u_long) (r) | ((u_long) (g) << 8) | ((u_long) (b) << 16) | ((u_long) (a) << 24) | ((u_long) (q) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u_long) (scax0) | ((u_long) (scax1) << 16) | ((u_long) (scay0) << 32) | ((u_long) (scay1) << 48))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u_long) (ate) | ((u_long) (atst) << 1) | ((u_long) (aref) << 4) | ((u_long) (afail) << 12) | ((u_long) (date) << 14) \
            | ((u_long) (datm) << 15) | ((u_long) (zte) << 16) | ((u_long) (ztst) << 17))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long) (tbp) | ((u_long) (tbw) << 14) | ((u_long) (psm) << 20) | ((u_long) (tw) << 26) | ((u_long) (th) << 30) \
            | ((u_long) (tcc) << 34) | ((u_long) (tfx) << 35) | ((u_long) (cbp) << 37) | ((u_long) (cpsm) << 51) \
            | ((u_long) (csm) << 55) | ((u_long) (csa) << 56) | ((u_long) (cld) << 61))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u_long) (lcm) | ((u_long) (mxl) << 2) | ((u_long) (mmag) << 5) | ((u_long) (mmin) << 6) | ((u_long) (mtba) << 9) \
            | ((u_long) (l) << 19) | ((u_long) (k) << 32))
#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u_long) (ta0) | ((u_long) (aem) << 15) | ((u_long) (ta1) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u_long) (xdr))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long) (ssax) | ((u_long) (ssay) << 16) | ((u_long) (dsax) << 32) | ((u_long) (dsay) << 48) | ((u_long) (dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long) (rrw) | ((u_long) (rrh) << 32))
#define SCE_GS_SET_UV(u, v) ((u_long) (u) | ((u_long) (v) << 16))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long) (ofx) | ((u_long) (ofy) << 32))
#define SCE_GS_SET_XYZ(x, y, z) ((u_long) (x) | ((u_long) (y) << 16) | ((u_long) (z) << 32))
#define SCE_GS_SET_XYZF(x, y, z, f) ((u_long) (x) | ((u_long) (y) << 16) | ((u_long) (z) << 32) | ((u_long) (f) << 56))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u_long) (zbp) | ((u_long) (psm) << 24) | ((u_long) (zmsk) << 32))

// The numbers of its registers and the formats of pixels
#define SCE_GS_PRIM 0x00
#define SCE_GS_NOCLEAR 0
#define SCE_GS_RGBAQ 0x01
#define SCE_GS_CLEAR 1
#define SCE_GS_ZALWAYS 1
#define SCE_GS_ST 0x02
#define SCE_GS_ZGEQUAL 2
#define SCE_GS_DEPTH_GEQUAL 2
#define SCE_GS_UV 0x03
#define SCE_GS_ZGREATER 3
#define SCE_GS_DEPTH_GREATER 3
#define SCE_GS_XYZF2 0x04
#define SCE_GS_XYZ2 0x05
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_PRIM_SPRITE 6
#define SCE_GS_TEX0_2 0x07
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_CLAMP_2 0x09
#define SCE_GS_FOG 0x0A
#define SCE_GS_XYZF3 0x0C
#define SCE_GS_XYZ3 0x0D
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_TEX1_2 0x15
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_XYOFFSET_2 0x19
#define SCE_GS_PRMODECONT 0x1A
#define SCE_GS_PRMODE 0x1B
#define SCE_GS_TEXCLUT 0x1C
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_MIPTBP1_2 0x35
#define SCE_GS_MIPTBP2_1 0x36
#define SCE_GS_TEXA 0x3B
#define SCE_GS_FOGCOL 0x3D
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_SCISSOR_2 0x41
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_ALPHA_2 0x43
#define SCE_GS_DIMX 0x44
#define SCE_GS_DTHE 0x45
#define SCE_GS_COLCLAMP 0x46
#define SCE_GS_TEST_1 0x47
#define SCE_GS_TEST_2 0x48
#define SCE_GS_PABE_1 0x49
#define SCE_GS_PABE 0x49
#define SCE_GS_FBA_1 0x4A
#define SCE_GS_FBA_2 0x4B
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_FRAME_2 0x4D
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_ZBUF_2 0x4F
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53
#define SCE_GS_SIGNAL 0x60
#define SCE_GS_FINISH 0x61
#define SCE_GS_PSMCT32 0
#define SCE_GS_PSMCT24 1
#define SCE_GS_PSMCT16 2
#define SCE_GS_PSMCT16S 10
#define SCE_GS_PSMT8 19
#define SCE_GS_PSMT4 20
#define SCE_GS_PSMT8H 27
#define SCE_GS_PSMT4HL 36
#define SCE_GS_PSMT4HH 44
#define SCE_GS_PSMZ32 48
#define SCE_GS_PSMZ24 49
#define SCE_GS_PSMZ16 50
#define SCE_GS_PSMZ16S 58
#define SCE_GS_NOINTERLACE 0
#define SCE_GS_FIELD 0
#define SCE_GS_INTERLACE 1
#define SCE_GS_FRAME 1
#define SCE_GS_NTSC 2
#define SCE_GS_PAL 3

// The codes of vector interface 1
#define SCE_VIF1_SET_BASE(base, irq) ((u_int) (base) | ((u_int) 0x03 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_DIRECT(count, irq) ((u_int) (count) | ((u_int) 0x50 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_FLUSH(irq) (((u_int) 0x11 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_FLUSHA(irq) (((u_int) 0x13 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_FLUSHE(irq) (((u_int) 0x10 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_ITOP(itops, irq) ((u_int) (itops) | ((u_int) 0x04 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_MARK(mark, irq) ((u_int) (mark) | ((u_int) 0x07 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_MSCAL(vuaddr, irq) ((u_int) (vuaddr) | ((u_int) 0x14 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_MSCALF(vuaddr, irq) ((u_int) (vuaddr) | ((u_int) 0x15 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_MSCNT(irq) (((u_int) 0x17 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_MSKPATH3(msk, irq) ((u_int) (msk) | ((u_int) 0x06 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_NOP(irq) ((u_int) (irq) << 31)
#define SCE_VIF1_SET_OFFSET(offset, irq) ((u_int) (offset) | ((u_int) 0x02 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_STCYCL(wl, cl, irq) ((u_int) (cl) | ((u_int) (wl) << 8) | ((u_int) 0x01 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_STMASK(irq) (((u_int) 0x20 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_UNPACK(vuaddr, num, cmd, irq) \
    ((u_int) (vuaddr) | ((u_int) (num) << 16) | ((u_int) (0x60 | (cmd)) << 24) | ((u_int) (irq) << 31))

// The end of an interrupt handler: Sony's macro
#define ExitHandler() __asm__ __volatile__("sync.l; ei")

// Waits until everything written has arrived. The name is ours
#define SYNC() __asm__ __volatile__("sync.l")

// The game's own programs for vector unit 1, which aren't C: a chain that loads them
extern QWdata DMA_VU1UNIFY[];

// Sony: the EE's registers, with the names of its eeregs.h, which has them all as volatile. Only those that the game uses
#define T0_COUNT ((volatile u_int *) 0x10000000)            // counter 0
#define T0_MODE ((volatile u_int *) 0x10000010)
#define IPU_CMD ((volatile u_int *) 0x10002000)             // a command for the picture decoder, or what it found
#define IPU_CTRL ((volatile u_int *) 0x10002010)
#define IPU_BP ((volatile u_int *) 0x10002020)              // where the picture decoder is in its input
#define D0_CHCR ((volatile u_int *) 0x10008000)             // DMA channel 0, to vector unit 0
#define D0_QWC ((volatile u_int *) 0x10008020)
#define D0_TADR ((volatile u_int *) 0x10008030)
#define D1_CHCR ((volatile u_int *) 0x10009000)             // channel 1, to vector unit 1
#define D1_QWC ((volatile u_int *) 0x10009020)
#define D1_TADR ((volatile u_int *) 0x10009030)
#define D2_CHCR ((volatile u_int *) 0x1000A000)             // channel 2, to the graphics interface
#define D2_QWC ((volatile u_int *) 0x1000A020)
#define D2_TADR ((volatile u_int *) 0x1000A030)
#define D3_CHCR ((volatile u_int *) 0x1000B000)             // channel 3, from the picture decoder
#define D3_MADR ((volatile u_int *) 0x1000B010)
#define D3_QWC ((volatile u_int *) 0x1000B020)
#define D4_CHCR ((volatile u_int *) 0x1000B400)             // channel 4, to the picture decoder
#define D4_MADR ((volatile u_int *) 0x1000B410)
#define D4_QWC ((volatile u_int *) 0x1000B420)
#define D4_TADR ((volatile u_int *) 0x1000B430)
#define D8_CHCR ((volatile u_int *) 0x1000D000)             // channel 8, from the scratchpad
#define D8_MADR ((volatile u_int *) 0x1000D010)
#define D8_QWC ((volatile u_int *) 0x1000D020)
#define D8_SADR ((volatile u_int *) 0x1000D080)
#define D9_CHCR ((volatile u_int *) 0x1000D400)             // channel 9, to the scratchpad
#define D9_MADR ((volatile u_int *) 0x1000D410)
#define D9_QWC ((volatile u_int *) 0x1000D420)
#define D9_SADR ((volatile u_int *) 0x1000D480)
// Bits of a channel's CHCR. The names are ours
#define CHCR_FROM_MEM 0x001             // the data go from the memory to the device
#define CHCR_CHAIN 0x004                // the tags in the data tell what comes next
#define CHCR_TAG 0x040                  // sends the tags, too
#define CHCR_START 0x100                // starts the channel, and is 1 until it is done
// What the tag of a chain says, in the upper bits of its first word: where its data are, and where the next tag is. The names are ours
#define DMATAG_CNT 0x10000000           // the data stand behind the tag, and the next tag behind them
#define DMATAG_REF 0x30000000           // the tag has the address of the data. The next tag stands behind it
#define DMATAG_CALL 0x50000000          // the tag has the address of another chain
#define DMATAG_RET 0x60000000           // back to the tag behind the last DMATAG_CALL
#define DMATAG_END 0x70000000
#define D_CTRL ((volatile u_int *) 0x1000E000)
#define D_STAT ((volatile u_int *) 0x1000E010)              // a bit for each channel: writing a 1 clears its "finished"
#define D_ENABLER ((volatile u_int *) 0x1000F520)           // whether the DMA controller is stopped, to read
#define D_ENABLEW ((volatile u_int *) 0x1000F590)           // ... and to write
#define GS_PMODE ((volatile u_long *) 0x12000000)
#define GS_SMODE2 ((volatile u_long *) 0x12000020)
#define GS_DISPFB1 ((volatile u_long *) 0x12000070)
#define GS_DISPLAY1 ((volatile u_long *) 0x12000080)
#define GS_DISPFB2 ((volatile u_long *) 0x12000090)
#define GS_DISPLAY2 ((volatile u_long *) 0x120000A0)
#define GS_EXTWRITE ((volatile u_long *) 0x120000D0)
#define GS_BGCOLOR ((volatile u_long *) 0x120000E0)
#define GS_CSR ((volatile u_long *) 0x12001000)

#endif
