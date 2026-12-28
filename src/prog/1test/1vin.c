// 1vin.c -- the pictures of a film on their way to the picture decoder: a ring buffer of blocks of 2,048 bytes, and a DMA chain with a tag for each
//
// Every piece of the film has two time stamps, when it is to be shown and when it is to be decoded. They stand in a list of their own, with the
// place in the buffer to which they belong.

#include "common.h"

static int IsPtsInRegion(int tgt, int pos, int len, int size);
static void setD3_CHCR(u_int val);
static void setD4_CHCR(u_int val);
static void scTag2(QWORD *q, void *addr, u_int id, u_int qwc);
static int getFIFOindex(StVideoIn *Vi, void *addr);
static int ModifyTsOfViSystem(StVideoIn *Vi, StTSTAMP *new_ts);
static int OpenVideoInputSystem(StVideoIn *Vi, int size);
static int CloseVideoInputBuffer(StVideoIn *Vi);
static StVideoIn viBuf;

/*
================
IsPtsInRegion

Whether tgt is one of the len bytes from pos on, in a ring of size bytes
================
*/
static int IsPtsInRegion(int tgt, int pos, int len, int size)
{
    int off = (tgt + size - pos) % size;    // our name

    return off < len;
}

/*
================
setD3_CHCR

Sets the control register of the DMA channel from the picture decoder, with the DMA controller stopped meanwhile
================
*/
static void setD3_CHCR(u_int val)
{
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = val;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

/*
================
setD4_CHCR

Sets the control register of the DMA channel to the picture decoder, with the DMA controller stopped meanwhile
================
*/
static void setD4_CHCR(u_int val)
{
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = val;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

/*
================
scTag2

Writes a DMA tag to q: qwc quadwords at addr. Its kind id is 0 for the last block, 3 for one with another tag behind it, 2 for a jump to addr.
================
*/
static void scTag2(QWORD *q, void *addr, u_int id, u_int qwc)
{
    q->l[0] = ((u_long) (u_int) addr << 32) | ((u_long) id << 28) | qwc;
}

/*
================
getFIFOindex

In which block of the ring buffer addr is. The end of the chain counts as the first one.
================
*/
static int getFIFOindex(StVideoIn *Vi, void *addr)
{
    if (addr == (void *) DMA_ADDRESS(Vi->tag + Vi->n + 1)) {
        return 0;
    }

    return ((u_int) addr - (u_int) Vi->data) / 2048;
}

/*
================
ResetOfViSystem

Empties the buffer and sets up the chain: a tag for each block, and one at the end that goes back to the first
================
*/
int ResetOfViSystem(StVideoIn *Vi)
{
    int ii;

    Vi->dmaStart = 0;
    Vi->dmaN = 0;
    Vi->readBytes = 0;
    Vi->isActive = 1;

    Vi->count_ts = 0;
    Vi->wt_ts = 0;
    for (ii = 0; ii < Vi->n_ts; ii++) {
        Vi->ts[ii].pts = -1;
        Vi->ts[ii].dts = -1;
        Vi->ts[ii].pos = 0;
        Vi->ts[ii].len = 0;
    }

    for (ii = 0; ii < Vi->n; ii++) {
        scTag2((QWORD *) &Vi->tag[ii], (void *) DMA_ADDRESS(&Vi->data[ii * 128]), 3, 128);
    }
    scTag2((QWORD *) &Vi->tag[ii], (void *) DMA_ADDRESS(Vi->tag), 2, 0);

    *D4_QWC = 0;
    *D4_MADR = DMA_ADDRESS(Vi->data);
    *D4_TADR = DMA_ADDRESS(Vi->tag);
    setD4_CHCR(CHCR_CHAIN | CHCR_FROM_MEM);

    return 1;
}

/*
================
GetBottomOfViSystem

Returns the free part of the buffer, in at most two pieces. Two blocks always stay free.
================
*/
void GetBottomOfViSystem(StVideoIn *Vi, u_char **Bottom0, int *Left0, u_char **Bottom1, int *Left1)
{
    WaitSema(Vi->sema);

    {
        int fs = (Vi->dmaStart + Vi->dmaN) * 2048;    // our name
        int fn = (Vi->n - Vi->dmaN - 2) * 2048;
        int es = (fs + Vi->readBytes) % Vi->buffSize;    // our name
        int en = fn - Vi->readBytes;

        if (Vi->buffSize - es >= en) {
            *Bottom0 = (u_char *) Vi->data + es;
            *Left0 = en;
            *Bottom1 = NULL;
            *Left1 = 0;
        } else {
            *Bottom0 = (u_char *) Vi->data + es;
            *Left0 = Vi->buffSize - es;
            *Bottom1 = (u_char *) Vi->data;
            *Left1 = en - (Vi->buffSize - es);
        }
    }

    SignalSema(Vi->sema);
}

/*
================
ProceedPointerOfViSystem

Notes that size bytes have been written there
================
*/
void ProceedPointerOfViSystem(StVideoIn *Vi, int size)
{
    WaitSema(Vi->sema);
    Vi->readBytes += size;
    Vi->totalBytes += size;
    SignalSema(Vi->sema);
}

/*
================
FlushOfViSystem

Rounds the bytes that wait up to a whole block, so that the last ones are sent as well
================
*/
void FlushOfViSystem(StVideoIn *Vi)
{
    WaitSema(Vi->sema);

    Vi->readBytes = ROUND_UP(Vi->readBytes, 2048);

    SignalSema(Vi->sema);
}

/*
================
AddDmaOfViSystem

Hands all blocks that are full to the DMA controller, behind those that it still has, and starts the channel to the picture decoder. Returns 0 while
that is stopped.
================
*/
int AddDmaOfViSystem(StVideoIn *Vi)
{
    int isNewData = 0;
    int read_n;
    int start;    // our name

    WaitSema(Vi->sema);
    if (!Vi->isActive) {
        printf("DMA ADD not active\n");
        SignalSema(Vi->sema);
        return 0;
    }

    setD4_CHCR(CHCR_CHAIN | CHCR_FROM_MEM);
    {
        int consume;    // our name

        consume = getFIFOindex(Vi, (void *) *D4_MADR);
        consume = (consume + Vi->n - Vi->dmaStart) % Vi->n;
        Vi->dmaStart = (Vi->dmaStart + consume) % Vi->n;
        Vi->dmaN -= consume;
    }
    start = (Vi->dmaStart + Vi->dmaN) % Vi->n;
    read_n = Vi->readBytes / 2048;
    Vi->readBytes -= read_n * 2048;
    if (read_n > 0) {
        int last = (Vi->dmaStart + Vi->dmaN + Vi->n - 1) % Vi->n;    // our name

        scTag2((QWORD *) &Vi->tag[last], &Vi->data[last * 128], 3, 128);
        isNewData = 1;
    }
    {
        int index = start;
        int ii;

        for (ii = 0; ii < read_n; ii++) {
            u_int id = ii == read_n - 1 ? 0 : 3;    // our name

            scTag2((QWORD *) &Vi->tag[index], &Vi->data[index * 128], id, 128);
            index = (index + 1) % Vi->n;
        }
    }
    Vi->dmaN += read_n;
    if (Vi->dmaN) {
        u_int d4chcr = *D4_CHCR;

        if (isNewData) {
            d4chcr = (d4chcr & 0x0FFFFFFF) | DMATAG_REF;
        }
        setD4_CHCR(d4chcr | CHCR_START);
    }
    SignalSema(Vi->sema);
    return 1;
}

/*
================
StopDmaOfViSystem

Stops the picture decoder and its two DMA channels, and notes their state
================
*/
int StopDmaOfViSystem(StVideoIn *Vi)
{
    WaitSema(Vi->sema);

    Vi->isActive = 0;

    setD4_CHCR(CHCR_CHAIN | CHCR_FROM_MEM);

    Vi->env.d4madr = *D4_MADR;
    Vi->env.d4tadr = *D4_TADR;
    Vi->env.d4qwc = *D4_QWC;
    Vi->env.d4chcr = *D4_CHCR;

    while (*IPU_CTRL & 0xF0) {
    }

    setD3_CHCR(0);
    Vi->env.d3madr = *D3_MADR;
    Vi->env.d3qwc = *D3_QWC;
    Vi->env.d3chcr = *D3_CHCR;

    Vi->env.ipubp = *IPU_BP;
    Vi->env.ipuctrl = *IPU_CTRL;

    SignalSema(Vi->sema);

    return 1;
}

/*
================
RestartDmaOfViSystem

Goes on after StopDmaOfViSystem(). What the picture decoder had taken but not used is sent once more, for which the channel goes back, perhaps by one
block.
================
*/
int RestartDmaOfViSystem(StVideoIn *Vi)
{
    int bp;
    int fp;
    int ifc;
    u_int d4madr_next;
    u_int d4qwc_next;
    u_int d4tadr_next;
    u_int d4chcr_next;
    int index;
    int index_next;
    int id;

    WaitSema(Vi->sema);

    bp = Vi->env.ipubp & 0x7F;
    fp = (Vi->env.ipubp >> 16) & 3;
    ifc = (Vi->env.ipubp >> 8) & 0xF;

    d4madr_next = Vi->env.d4madr - (fp + ifc) * 16;
    d4qwc_next = Vi->env.d4qwc + (fp + ifc);
    d4tadr_next = Vi->env.d4tadr;
    d4chcr_next = Vi->env.d4chcr | CHCR_START;

    if (d4madr_next < (u_int) Vi->data) {
        d4qwc_next = ((u_int) Vi->data - d4madr_next) >> 4;
        d4madr_next += Vi->n * 2048;
        d4tadr_next = DMA_ADDRESS(Vi->tag);
        id = Vi->env.d4madr == (u_int) Vi->data || Vi->env.d4madr == (u_int) Vi->data + Vi->n * 2048 ? 0 : 3;
        d4chcr_next = (Vi->env.d4chcr & 0x0FFFFFFF) | (id << 28) | CHCR_START;

        if ((Vi->n - Vi->dmaStart) % Vi->n < 0 || (Vi->n - Vi->dmaStart) % Vi->n >= Vi->dmaN) {
            Vi->dmaStart = Vi->n - 1;
            Vi->dmaN++;
        }
    } else {
        index = getFIFOindex(Vi, (void *) Vi->env.d4madr);
        index_next = getFIFOindex(Vi, (void *) d4madr_next);
        if (index != index_next) {
            d4tadr_next = DMA_ADDRESS(&Vi->tag[index]);
            d4qwc_next = ((u_int) &Vi->data[index * 128] - d4madr_next) >> 4;
            id = (u_int) Vi->data + (Vi->env.d4madr - (u_int) Vi->data) % (Vi->n * 2048)
                    == (u_int) &Vi->data[((Vi->dmaStart + Vi->dmaN) % Vi->n) * 128] ? 0 : 3;
            d4chcr_next = (Vi->env.d4chcr & 0x0FFFFFFF) | (id << 28) | CHCR_START;

            if ((index_next + Vi->n - Vi->dmaStart) % Vi->n < 0 || (index_next + Vi->n - Vi->dmaStart) % Vi->n >= Vi->dmaN) {
                Vi->dmaStart = index_next;
                Vi->dmaN++;
            }
        }
    }

    if (Vi->env.d3madr != 0 && Vi->env.d3qwc != 0) {
        *D3_MADR = Vi->env.d3madr;
        *D3_QWC = Vi->env.d3qwc;
        setD3_CHCR(Vi->env.d3chcr | CHCR_START);
    }

    if (Vi->dmaN != 0) {
        while ((int) *IPU_CTRL < 0) {
        }
        *IPU_CMD = bp;
        while ((int) *IPU_CTRL < 0) {
        }
    }

    *D4_MADR = d4madr_next;
    *D4_TADR = d4tadr_next;
    *D4_QWC = d4qwc_next;
    if (Vi->dmaN != 0) {
        setD4_CHCR(d4chcr_next);
    }

    *IPU_CTRL = Vi->env.ipuctrl;

    Vi->isActive = 1;

    SignalSema(Vi->sema);

    return 1;
}

/*
================
IsActiveOfViSystem

Whether the channel to the picture decoder may run
================
*/
int IsActiveOfViSystem(StVideoIn *Vi)
{
    int ret;

    WaitSema(Vi->sema);
    ret = Vi->isActive;
    SignalSema(Vi->sema);

    return ret;
}

/*
================
GetCountOfViSystem

Returns how many bytes the picture decoder has not got yet
================
*/
int GetCountOfViSystem(StVideoIn *Vi)
{
    int ret;

    WaitSema(Vi->sema);
    ret = Vi->dmaN * 2048 + Vi->readBytes;
    SignalSema(Vi->sema);

    return ret;
}

/*
================
ModifyTsOfViSystem

The bytes of new_ts are written over older ones: takes them away from the time stamps that belonged to those
================
*/
static int ModifyTsOfViSystem(StVideoIn *Vi, StTSTAMP *new_ts)
{
    StTSTAMP *ts;
    int rd = (Vi->wt_ts - Vi->count_ts + Vi->n_ts) % Vi->n_ts;
    int datasize = Vi->n * 2048;
    int loop = 1;
    int len;

    if (Vi->count_ts > 0) {
        while (loop) {
            ts = &Vi->ts[rd];

            if (ts->len == 0 || new_ts->len == 0) {
                break;
            }

            if (IsPtsInRegion(ts->pos, new_ts->pos, new_ts->len, datasize)) {
                len = MIN(new_ts->pos + new_ts->len - ts->pos, ts->len);

                ts->pos = (ts->pos + len) % datasize;
                ts->len -= len;

                if (ts->len == 0) {
                    if (ts->pts >= 0) {
                        ts->pts = -1;
                        ts->dts = -1;
                        ts->pos = 0;
                        ts->len = 0;
                    }
                    Vi->count_ts = MAX(Vi->count_ts - 1, 0);
                }
            } else {
                loop = 0;
            }

            rd = (rd + 1) % Vi->n_ts;
        }
    }

    return 0;
}

/*
================
PutTsOfViSystem

Adds the time stamp of a new piece, if it has one. Returns 0 if there is no room for it.
================
*/
int PutTsOfViSystem(StVideoIn *Vi, StTSTAMP *ts)
{
    int ret = 0;

    WaitSema(Vi->sema);
    if (Vi->count_ts < Vi->n_ts) {
        ModifyTsOfViSystem(Vi, ts);

        if (ts->pts >= 0 || ts->dts >= 0) {
            Vi->ts[Vi->wt_ts].pts = ts->pts;
            Vi->ts[Vi->wt_ts].dts = ts->dts;
            Vi->ts[Vi->wt_ts].pos = ts->pos;
            Vi->ts[Vi->wt_ts].len = ts->len;

            Vi->count_ts++;
            Vi->wt_ts = (Vi->wt_ts + 1) % Vi->n_ts;
        }
        ret = 1;
    }

    SignalSema(Vi->sema);

    return ret;
}

/*
================
GetTsOfViSystem

Returns in ts the time stamp of the bytes that the picture decoder is reading, or -1 for both times if they have none, and takes it off the list
================
*/
int GetTsOfViSystem(StVideoIn *Vi, StTSTAMP *ts)
{
    u_int d4madr = *D4_MADR;
    u_int ipubp = *IPU_BP;
    int bp;
    int fp = (ipubp >> 16) & 3;
    int ifc = (ipubp >> 8) & 0xF;
    u_int d4madr_next;
    int datasize;
    int isEnd;
    int tscount;
    int wt;
    int i;

    WaitSema(Vi->sema);

    bp = Vi->env.ipubp & 0x7F;
    d4madr_next = d4madr - (fp + ifc) * 16;
    datasize = Vi->n * 2048;

    ts->pts = -1;
    ts->dts = -1;

    d4madr_next = (d4madr_next + (bp >> 3) + datasize - (u_int) Vi->data) % datasize;

    tscount = Vi->count_ts;
    wt = Vi->wt_ts;

    for (i = 0, isEnd = 0; i < tscount && !isEnd; i++) {
        int rd = (wt - tscount + Vi->n_ts + i) % Vi->n_ts;    // our name

        if (IsPtsInRegion(d4madr_next, Vi->ts[rd].pos, Vi->ts[rd].len, datasize)) {
            ts->pts = Vi->ts[rd].pts;
            ts->dts = Vi->ts[rd].dts;
            Vi->ts[rd].pts = -1;
            Vi->ts[rd].dts = -1;

            isEnd = 1;
            Vi->count_ts -= MIN(Vi->count_ts, 1);
        }
    }

    SignalSema(Vi->sema);

    return 1;
}

/*
================
OpenVideoInputSystem

Gets the buffer of size blocks, its chain and its list of time stamps
================
*/
static int OpenVideoInputSystem(StVideoIn *Vi, int size)
{
    void *data;
    void *tag;
    void *ts;

    data = _QmemalignDEB(64, size * 2048, "1test/1vin.c", 657);
    tag = _QmemalignDEB(64, (size + 1) * 16, "1test/1vin.c", 658);
    {
        int n_ts = size * 2;    // our name

        ts = _QmemalignDEB(16, n_ts * sizeof(StTSTAMP), "1test/1vin.c", 659);
    }

    Vi->ua_data = data;
    Vi->ua_tag = tag;
    Vi->ua_ts = ts;

    Vi->data = (u_long128 *) ROUND_UP((int) data, 64);
    Vi->tag = (u_long128 *) UNCACHED(ROUND_UP((int) tag, 64));
    Vi->ts = (StTSTAMP *) ROUND_UP((int) ts, 16);

    Vi->n = size;
    Vi->buffSize = size * 2048;
    Vi->n_ts = size * 2;

    {
        struct SemaParam param;    // our name

        param.initCount = 1;
        param.maxCount = 1;
        Vi->sema = CreateSema(&param);
    }

    ResetOfViSystem(Vi);
    Vi->totalBytes = 0;

    return 1;
}

/*
================
CloseVideoInputBuffer

Stops the channel and frees all that
================
*/
static int CloseVideoInputBuffer(StVideoIn *Vi)
{
    setD4_CHCR(CHCR_CHAIN | CHCR_FROM_MEM);
    *D4_QWC = 0;
    *D4_MADR = 0;
    *D4_TADR = 0;

    DeleteSema(Vi->sema);
    QfreeX(Vi->ua_data);
    QfreeX(Vi->ua_tag);
    QfreeX(Vi->ua_ts);

    return 1;
}

/*
================
OpenViSystem

Gets a buffer of 512 KB for the film. Returns it.
================
*/
void *OpenViSystem(void)
{
    OpenVideoInputSystem(&viBuf, 256);

    return &viBuf;
}

/*
================
CloseViSystem

Frees it
================
*/
void CloseViSystem(void)
{
    CloseVideoInputBuffer(&viBuf);
}
