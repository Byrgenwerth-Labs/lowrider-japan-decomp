// 1video.c -- decodes the pictures of a film in a thread of its own, with Sony's library, which calls functions here for its input

#include "common.h"

static int PutTimeStampOfVideoDecode(StVideoDec *vd, long pts_val, long dts_val, u_char *start, int len);
static int CallbackForError(sceMpeg *mp, sceMpegCbDataError *cberror, void *anyData);
static int CallbackForNodata(sceMpeg *mp, sceMpegCbData *cbdata, void *Data);
static int CallbackForStopdma(sceMpeg *mp, sceMpegCbData *cbdata, void *Data);
static int CallbackForRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *Data);
static void ResetVideoDecoder(StVideoDec *vdec);
static void AbortVideoDecoder(StVideoDec *vd);
static u_int SetStateOfVideoDecode(StVideoDec *vd, u_int state);
static int GetInputSizeOfVideoDecoder(StVideoDec *vd);
static void ThreadVideoDecode(void *param);
static int OpenVideoDecoder(StVideoDec *vd, void *ReadSys, void *VideoIn, void *VideoOut);
static int CloseVideoDecoder(StVideoDec *vd);
static StVTHREAD vthread;
static StVideoDec videoDec;

/*
================
PutTimeStampOfVideoDecode

Hands the two time stamps of a piece, len bytes from start on in the input buffer, to the input system. Returns 0 if its list is full.
================
*/
static int PutTimeStampOfVideoDecode(StVideoDec *vd, long pts_val, long dts_val, u_char *start, int len)
{
    StVideoIn *vi = vd->Vin;
    StTSTAMP ts;

    ts.pts = pts_val;
    ts.dts = dts_val;
    ts.pos = start - (u_char *) vi->data;
    ts.len = len;
    return PutTsOfViSystem(vi, &ts);
}

/*
================
CallbackForError

The library calls this when something is wrong in the film: prints what
================
*/
static int CallbackForError(sceMpeg *mp, sceMpegCbDataError *cberror, void *anyData)
{
    printf("%s\n", cberror->errMessage);
    return 1;
}

/*
================
CallbackForNodata

The library calls this when the picture decoder has nothing to do: lets the reading go on and sends what is there
================
*/
static int CallbackForNodata(sceMpeg *mp, sceMpegCbData *cbdata, void *Data)
{
    StVideoDec *vd = Data;    // our name

    ThreadChange();
    AddDmaOfViSystem(vd->Vin);
    return 1;
}

/*
================
CallbackForStopdma

The library calls this when the picture decoder has to stop
================
*/
static int CallbackForStopdma(sceMpeg *mp, sceMpegCbData *cbdata, void *Data)
{
    StVideoDec *vd = Data;    // our name

    StopDmaOfViSystem(vd->Vin);
    return 1;
}

/*
================
CallbackForRestartDMA

The library calls this when the picture decoder may go on
================
*/
static int CallbackForRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *Data)
{
    StVideoDec *vd = Data;    // our name

    RestartDmaOfViSystem(vd->Vin);
    return 1;
}

/*
================
CallbackForTimeStamp

The library asks for the time stamps of the picture that comes next
================
*/
int CallbackForTimeStamp(sceMpeg *mp, sceMpegCbDataTimeStamp *cbts, void *Data)
{
    StTSTAMP ts;

    GetTsOfViSystem(((StVideoDec *) Data)->Vin, &ts);
    cbts->pts = ts.pts;
    cbts->dts = ts.dts;
    return 1;
}

/*
================
CallbackOfM2V

The demultiplexer calls this for each piece of picture data: copies it into the input buffer, past the cache, and notes its time stamps. Returns 0 if
there was no room.
================
*/
int CallbackOfM2V(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
    StVideoDec *vd = data;
    StMvREAD *rb = vd->read;
    u_char *ps0 = str->data;
    u_char *ps1 = rb->ReadBuff;
    int s0 = MIN(ps1 + rb->ReadBuffSize - ps0, str->len);
    int s1 = str->len - s0;
    u_char *bottom0;
    u_char *bottom1;
    int left0;
    int left1;
    int len;

    GetBottomOfViSystem(vd->Vin, &bottom0, &left0, &bottom1, &left1);
    len = copy2area((u_char *) UNCACHED(bottom0), left0, (u_char *) UNCACHED(bottom1), left1, ps0, s0, ps1, s1);

    if (len > 0) {
        if (!PutTimeStampOfVideoDecode(vd, str->pts, str->dts, bottom0, len)) {
            printf("pts buffer overflow\n");
        }
    }
    ProceedPointerOfViSystem(vd->Vin, len);
    return len > 0;
}

/*
================
ResetVideoDecoder

Begins anew
================
*/
static void ResetVideoDecoder(StVideoDec *vdec)
{
    vdec->state = VD_STATE_NORMAL;
}

/*
================
AbortVideoDecoder

The decoder is to stop before the next picture
================
*/
static void AbortVideoDecoder(StVideoDec *vd)
{
    vd->state = VD_STATE_ABORT;
}

/*
================
GetStateOfVideoDecode

What the decoder does, VD_STATE_...
================
*/
u_int GetStateOfVideoDecode(StVideoDec *vd)
{
    return vd->state;
}

/*
================
SetStateOfVideoDecode

Changes that and returns what it did before
================
*/
static u_int SetStateOfVideoDecode(StVideoDec *vd, u_int state)
{
    u_int old = vd->state;

    vd->state = state;
    return old;
}

/*
================
GetInputSizeOfVideoDecoder

Returns how many bytes wait in the input buffer
================
*/
static int GetInputSizeOfVideoDecoder(StVideoDec *vd)
{
    return GetCountOfViSystem(vd->Vin);
}

/*
================
GetFreeSizeOfVDInputBuffer

Returns how many bytes there is room for in the input buffer. Nothing calls it.
================
*/
int GetFreeSizeOfVDInputBuffer(StVideoDec *vd)
{
    u_char *Bottom0;
    u_char *Bottom1;
    int Left0;
    int Left1;

    GetBottomOfViSystem(vd->Vin, &Bottom0, &Left0, &Bottom1, &Left1);
    return Left0 + Left1;
}

/*
================
SetModeOfVideoDecode

Sets which of the three kinds of pictures, I, P and B, are decoded and which are left out. Nothing calls it.
================
*/
void SetModeOfVideoDecode(StVideoDec *vd, int ni, int np, int nb)
{
    sceMpegSetDecodeMode(&vd->mpeg, ni, np, nb);
}

/*
================
FlushOfVideoDecoder

At the end of the file: adds the code for the end of the film and sends the rest. Returns 0 as long as there is no room for the code.
================
*/
int FlushOfVideoDecoder(StVideoDec *vd)
{
    static u_char seq_end_code[4] = { 0x00, 0x00, 0x01, 0xB7 };
    u_char *bottom0;
    u_char *bottom1;
    int left0;
    int left1;

    GetBottomOfViSystem(vd->Vin, &bottom0, &left0, &bottom1, &left1);
    if (left0 + left1 < 4) {
        return 0;
    }

    ProceedPointerOfViSystem(vd->Vin, copy2area((u_char *) UNCACHED(bottom0), left0, (u_char *) UNCACHED(bottom1), left1, seq_end_code, 4, NULL, 0));
    FlushOfViSystem(vd->Vin);
    if (vd->state == VD_STATE_NORMAL) {
        vd->state = VD_STATE_FLUSH;
    }
    return 1;
}

/*
================
IsFlushedOfVideoDecoder

Whether all that was read has been decoded
================
*/
int IsFlushedOfVideoDecoder(StVideoDec *vd)
{
    return GetInputSizeOfVideoDecoder(vd) == 0 && sceMpegIsRefBuffEmpty(&vd->mpeg);
}

/*
================
DecodeBitstream

Decodes one picture after the other into the output system, waiting while that has no room. With the first picture come the size of the film and so
the
packets that draw it. Returns -1 if it was stopped, otherwise 1.
================
*/
int DecodeBitstream(StVideoDec *vd)
{
    StVideoOut *vo = vd->Vout;
    int status = 1;

    while (!sceMpegIsEnd(&vd->mpeg)) {
        u_int state;    // our name

        state = GetStateOfVideoDecode(vd);
        if (state == VD_STATE_ABORT) {
            status = -1;
            printf("decode thread: aborted\n");
            break;
        }

        {
            StVO_DATA *vo_data;

            while (!(vo_data = GetDataOfVoSystem(vo))) {
                ThreadChange();
            }

            {
                int ret;    // our name

                ret = sceMpegGetPicture(&vd->mpeg, (sceIpuRGB32 *) vo_data->v, 512 * 448 / (16 * 16));
                if (ret < 0) {
                    printf("sceMpegGetPicture() decode error");
                }
            }

            if (vd->mpeg.frameCount == 0) {
                int image_w = vd->mpeg.width;
                int image_h = vd->mpeg.height;
                int ii;

                for (ii = 0; ii < vo->size; ii++) {
                    SetPacketOfTexturImage(vo->Tag[ii].v[0], vo->Data[ii].v, 0, image_w, image_h);
                    SetPacketOfTexturImage(vo->Tag[ii].v[1], vo->Data[ii].v, 1, image_w, image_h);
                }
            }

            IncCountOfVoSystem(vo);
            ThreadChange();
        }
    }

    sceMpegReset(&vd->mpeg);
    return status;
}

/*
================
ThreadVideoDecode

The thread of the decoder: decodes the film and waits until its last picture has been shown
================
*/
static void ThreadVideoDecode(void *param)
{
    StVideoDec *vd = param;
    StVideoOut *vo = vd->Vout;

    ResetOfViSystem(vd->Vin);
    ResetOfVoSystem(vo);
    DecodeBitstream(vd);
    while (vo->count != 0) {
    }
    SetStateOfVideoDecode(vd, VD_STATE_END);
}

/*
================
OpenVideoThread

Starts the thread
================
*/
void OpenVideoThread(void)
{
    struct ThreadParam th_param;

    vthread.stack = _memalignDEB(64, 0x4000, "1test/1video.c", 451);

    th_param.entry = ThreadVideoDecode;
    th_param.stack = vthread.stack;
    th_param.stackSize = 0x4000;
    th_param.initPriority = 3;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    vthread.tid = CreateThread(&th_param);
    StartThread(vthread.tid, &videoDec);
}

/*
================
CloseVideoThread

Ends the thread and frees its stack
================
*/
void CloseVideoThread(void)
{
    TerminateThread(vthread.tid);
    DeleteThread(vthread.tid);
    free(vthread.stack);
}

/*
================
OpenVideoDecoder

Gets the memory of the decoder and has it call the functions above
================
*/
static int OpenVideoDecoder(StVideoDec *vd, void *ReadSys, void *VideoIn, void *VideoOut)
{
    void *work;

    work = _QmemalignDEB(64, 0xFD768, "1test/1video.c", 501);
    vd->Vout = VideoOut;
    vd->Vin = VideoIn;
    vd->read = ReadSys;
    vd->work = work;
    work = (void *) ROUND_UP((int) work, 64);

    sceMpegInit();
    sceMpegCreate(&vd->mpeg, work, 0xFD768);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbError, CallbackForError, NULL);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbNodata, CallbackForNodata, vd);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbStopDMA, CallbackForStopdma, vd);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbRestartDMA, CallbackForRestartDMA, vd);
    sceMpegAddCallback(&vd->mpeg, sceMpegCbTimeStamp, CallbackForTimeStamp, vd);
    ResetVideoDecoder(vd);
    sceMpegAddStrCallback(&videoDec.mpeg, sceMpegStrM2V, 0, CallbackOfM2V, vd);
    return 1;
}

/*
================
CloseVideoDecoder

Frees the decoder and its memory
================
*/
static int CloseVideoDecoder(StVideoDec *vd)
{
    sceMpegDelete(&vd->mpeg);
    QfreeX(vd->work);
    return 1;
}

/*
================
AbortVideo

Stops the film that is being played
================
*/
void AbortVideo(void)
{
    AbortVideoDecoder(&videoDec);
}

/*
================
OpenVideo

Gets the decoder ready, between the reading system, the input and the output system. Returns it.
================
*/
void *OpenVideo(void *ReadSys, void *VideoIn, void *VideoOut)
{
    OpenVideoDecoder(&videoDec, ReadSys, VideoIn, VideoOut);
    return &videoDec;
}

/*
================
CloseVideo

Frees it
================
*/
void CloseVideo(void)
{
    CloseVideoDecoder(&videoDec);
}

