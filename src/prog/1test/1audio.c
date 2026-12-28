// 1audio.c -- the sound of a film: from the file into a ring buffer here, and from there into one of the I/O processor, which the sound chip plays
//
// The state is AU_STATE_INIT while the header comes in, AU_STATE_PRESET while the I/O processor's buffer is filled for the first time, then
// AU_STATE_PLAY.

#include "common.h"

static int IsEnableAudioDecoder(void);
static void ChangeInputVolume(u_int Volume);
static void ChangeMasterVolume(u_int Volume);
static int IsPresetOfAudioDecoder(StAUDIO *ad);
static int SendToIOP(int dst, u_char *src, int size);
static int SendToIOP2Area(int Dest0, int Dsize0, int Dest1, int Dsize1, u_char *Sou0, int Ssize0, u_char *Sou1, int Ssize1);
static void iopGetArea(int *pd0, int *d0, int *pd1, int *d1, StAUDIO *ad, int pos);
static int SendToIopOfAudioDecoder(StAUDIO *ad);
static void PauseAudioDecoder(StAUDIO *ad);
static void ResetAudioDecoder(StAUDIO *ad);
static void ResumeAudioDecoder(StAUDIO *ad);
static int CallbackOfPCM(sceMpeg *MP, sceMpegCbDataStr *Stream, void *rbuff);
static int OpenAudioDecoder(StAUDIO *AD, void *MpegDec, void *ReadSys, int IopSize);
static int CloseAudioDecoder(StAUDIO *AD);
static StAUDIO AudioInfo;

/*
================
EnableAudioDecoder

Films have sound from now on
================
*/
void EnableAudioDecoder(void)
{
    AudioInfo.enable = 1;
}

/*
================
DisableAudioDecoder

Films have no sound from now on
================
*/
void DisableAudioDecoder(void)
{
    AudioInfo.enable = 0;
}

/*
================
IsEnableAudioDecoder

Whether films have sound
================
*/
static int IsEnableAudioDecoder(void)
{
    return AudioInfo.enable;
}

/*
================
ChangeInputVolume

Sets the volume of the sound that is played from a buffer, left and right
================
*/
static void ChangeInputVolume(u_int Volume)
{
    sceSdRemote(1, rSdSetParam, SD_P_BVOLL, Volume);
    sceSdRemote(1, rSdSetParam, SD_P_BVOLR, Volume);
}

/*
================
ChangeMasterVolume

Sets the volume of everything, left and right, on both halves of the sound chip
================
*/
static void ChangeMasterVolume(u_int Volume)
{
    int ii;

    for (ii = 0; ii < 2; ii++) {
        sceSdRemote(1, rSdSetParam, ii | SD_P_MVOLL, Volume);
        sceSdRemote(1, rSdSetParam, ii | SD_P_MVOLR, Volume);
    }
}

/*
================
audioDecBeginPut

Returns where the next sound data go: into the header as long as it is not complete, otherwise into the free part of the ring buffer. Each place has
at most two pieces, and len0 and len1 are their sizes.
================
*/
void audioDecBeginPut(StAUDIO *ad, u_char **ptr0, int *len0, u_char **ptr1, int *len1)
{
    if (ad->state == AU_STATE_INIT) {
        *ptr0 = (u_char *) &ad->head + ad->hdrCount;
        *len0 = sizeof(StStreamHEADER) + sizeof(StStreamBODY) - ad->hdrCount;
        *ptr1 = ad->AdsBuff;
        *len1 = ad->AdsBuffSize;
    } else {
        int len = ad->AdsBuffSize - ad->ReadPoint;

        if (ad->AdsBuffSize - ad->SendPoint >= len) {
            *ptr0 = ad->AdsBuff + ad->SendPoint;
            *len0 = len;
            *ptr1 = NULL;
            *len1 = 0;
        } else {
            *ptr0 = ad->AdsBuff + ad->SendPoint;
            *len0 = ad->AdsBuffSize - ad->SendPoint;
            *ptr1 = ad->AdsBuff;
            *len1 = len - (ad->AdsBuffSize - ad->SendPoint);
        }
    }
}

/*
================
audioDecEndPut

Notes that size bytes have been written there. When the header is complete it is printed, and the sound can be sent on.
================
*/
void audioDecEndPut(StAUDIO *AD, int size)
{
    if (AD->state == AU_STATE_INIT) {
        int hdr_add = MIN(size, sizeof(StStreamHEADER) + sizeof(StStreamBODY) - AD->hdrCount);

        AD->hdrCount += hdr_add;

        if (AD->hdrCount >= sizeof(StStreamHEADER) + sizeof(StStreamBODY)) {
            AD->state = AU_STATE_PRESET;

            printf("-------- audio information --------------------\n");
            printf("[%c%c%c%c]\n"
                    "header size:                            %d\n"
                    "type(0:PCM big, 1:PCM little, 2:ADPCM): %d\n"
                    "sampling rate:                          %dHz\n"
                    "channels:                               %d\n"
                    "interleave size:                        %d\n"
                    "interleave start block address:         %d\n"
                    "interleave end block address:           %d\n",
                    AD->head.id[0], AD->head.id[1], AD->head.id[2], AD->head.id[3],
                    AD->head.size, AD->head.type, AD->head.rate, AD->head.ch,
                    AD->head.interSize, AD->head.loopStart, AD->head.loopEnd);
            printf("[%c%c%c%c]\n"
                    "data size:                              %d\n",
                    AD->body.id[0], AD->body.id[1], AD->body.id[2], AD->body.id[3],
                    AD->body.size);
        }
        size -= hdr_add;
    }
    AD->SendPoint = (AD->SendPoint + size) % AD->AdsBuffSize;
    AD->ReadPoint += size;
    AD->TotalReadBytes += size;
}

/*
================
IsPresetOfAudioDecoder

Whether the I/O processor's buffer has been filled for the first time
================
*/
static int IsPresetOfAudioDecoder(StAUDIO *ad)
{
    return ad->TotalSendBytes >= ad->IopBuffSize;
}

/*
================
SendToIOP

Copies size bytes to the address dst of the I/O processor and waits until they are there. Returns size.
================
*/
static int SendToIOP(int dst, u_char *src, int size)
{
    sceSifDmaData dma;
    int did;

    if (size <= 0) {
        return 0;
    }
    dma.data = (u_int) src;
    dma.addr = dst;
    dma.size = size;
    dma.mode = 0;

    FlushCache(WRITEBACK_DCACHE);

    did = sceSifSetDma(&dma, 1);
    while (sceSifDmaStat(did) >= 0) {
    }

    return size;
}

/*
================
SendToIOP2Area

Copies two pieces to the I/O processor, where the room can be in two pieces as well. What doesn't fit stays behind. Returns how many bytes went.
================
*/
static int SendToIOP2Area(int Dest0, int Dsize0, int Dest1, int Dsize1, u_char *Sou0, int Ssize0, u_char *Sou1, int Ssize1)
{
    if (Dsize0 + Dsize1 < Ssize0 + Ssize1) {
        int over = Ssize0 + Ssize1 - (Dsize0 + Dsize1);

        Ssize1 -= over;
        if (Ssize1 < 0) {
            Ssize0 += Ssize1;
            Ssize1 = 0;
        }
    }

    if (Ssize0 >= Dsize0) {
        int len = Ssize0 - Dsize0;    // our name

        SendToIOP(Dest0, Sou0, Dsize0);
        SendToIOP(Dest1, Sou0 + Dsize0, len);
        SendToIOP(Dest1 + len, Sou1, Ssize1);
    } else if (Ssize1 >= Dsize0 - Ssize0) {
        int len = Dsize0 - Ssize0;    // our name

        SendToIOP(Dest0, Sou0, Ssize0);
        SendToIOP(Dest0 + Ssize0, Sou1, len);
        SendToIOP(Dest1, Sou1 + len, Ssize1 - len);
    } else {
        SendToIOP(Dest0, Sou0, Ssize0);
        SendToIOP(Dest0 + Ssize0, Sou1, Ssize1);
    }

    return Ssize0 + Ssize1;
}

/*
================
iopGetArea

Returns the free part of the I/O processor's ring buffer, in at most two pieces: from the end of the data to shortly before pos, where the sound is
being played
================
*/
static void iopGetArea(int *pd0, int *d0, int *pd1, int *d1, StAUDIO *ad, int pos)
{
    int len = (pos + ad->IopBuffSize - ad->IopLastPos - 1024) % ad->IopBuffSize;

    len = len / 1024 * 1024;
    if (ad->IopBuffSize - ad->IopLastPos >= len) {
        *pd0 = ad->IopBuff + ad->IopLastPos;
        *d0 = len;
        *pd1 = 0;
        *d1 = 0;
    } else {
        *pd0 = ad->IopBuff + ad->IopLastPos;
        *d0 = ad->IopBuffSize - ad->IopLastPos;
        *pd1 = ad->IopBuff;
        *d1 = len - (ad->IopBuffSize - ad->IopLastPos);
    }
}

/*
================
SendToIopOfAudioDecoder

Sends as much sound to the I/O processor as there is and as fits, in units of 1,024 bytes. Returns how many bytes went.
================
*/
static int SendToIopOfAudioDecoder(StAUDIO *ad)
{
    int pd0;
    int pd1;
    int d0;
    int d1;

    switch (ad->state) {
    case AU_STATE_INIT:
        return 0;

    case AU_STATE_PRESET:
        pd0 = ad->IopBuff + ad->TotalSendBytes % ad->IopBuffSize;
        d0 = ad->IopBuffSize - ad->TotalSendBytes;
        pd1 = 0;
        d1 = 0;
        break;

    case AU_STATE_PLAY: {
        int pos = (sceSdRemote(1, rSdBlockTransStatus, 0) & 0xFFFFFF) - ad->IopBuff;    // our name

        iopGetArea(&pd0, &d0, &pd1, &d1, ad, pos);
        break;
    }

    case AU_STATE_PAUSE:
        return 0;
    }

    {
        u_char *ps0;
        int s0;
        int s1;
        int count_send;

        ps0 = ad->AdsBuff + (ad->SendPoint - ad->ReadPoint + ad->AdsBuffSize) % ad->AdsBuffSize;
        s1 = ad->ReadPoint / 1024 * 1024;
        s0 = MIN(ad->AdsBuff + ad->AdsBuffSize - ps0, s1);
        s1 -= s0;

        count_send = 0;
        if (d0 + d1 >= 1024 && s0 + s1 >= 1024) {
            count_send = SendToIOP2Area(pd0, d0, pd1, d1, ps0, s0, ad->AdsBuff, s1);
        }

        ad->ReadPoint -= count_send;
        ad->TotalSendBytes += count_send;
        ad->IopLastPos = (ad->IopLastPos + count_send) % ad->IopBuffSize;

        return count_send;
    }
}

/*
================
PauseAudioDecoder

Stops the sound and notes where, and clears what the sound chip has in its own buffer
================
*/
static void PauseAudioDecoder(StAUDIO *ad)
{
    int ret;

    ad->state = AU_STATE_PAUSE;
    SetMasterVolume(0);

    ret = sceSdRemote(1, rSdBlockTrans, 0, SD_TRANS_MODE_STOP, 0, 0) & 0xFFFFFF;
    ad->IopPausePos = ret - ad->IopBuff;

    sceSdRemote(1, rSdVoiceTrans, 0, SD_TRANS_MODE_WRITE | SD_TRANS_BY_DMA, ad->IopClearData, 0x4000, 2048);
}

/*
================
ResetAudioDecoder

Stops the sound and forgets all data, for another film
================
*/
static void ResetAudioDecoder(StAUDIO *ad)
{
    PauseAudioDecoder(ad);

    ad->state = AU_STATE_INIT;
    ad->hdrCount = 0;
    ad->SendPoint = 0;
    ad->ReadPoint = 0;
    ad->TotalReadBytes = 0;
    ad->TotalSendBytes = 0;
    ad->IopLastPos = 0;
    ad->IopPausePos = 0;
}

/*
================
ResumeAudioDecoder

Plays the I/O processor's buffer again and again, beginning where the sound was stopped
================
*/
static void ResumeAudioDecoder(StAUDIO *ad)
{
    ChangeInputVolume(0x7FFF);
    sceSdRemote(1, rSdBlockTrans, 0, SD_TRANS_MODE_WRITE_FROM | SD_BLOCK_LOOP, ad->IopBuff, ad->IopBuffSize / 1024 * 1024,
            ad->IopBuff + ad->IopPausePos);
    ad->state = AU_STATE_PLAY;
}

/*
================
CallbackOfPCM

The demultiplexer calls this for each piece of sound: copies it, without the 4 bytes in front of it, into the ring buffer. Returns 1 if there was
room for something.
================
*/
static int CallbackOfPCM(sceMpeg *MP, sceMpegCbDataStr *Stream, void *rbuff)
{
    StMvREAD *rb = rbuff;
    void *ps0;
    void *ps1;
    int s0;
    int s1;

    ps0 = Stream->data;
    ps1 = rb->ReadBuff;

    ps0 = (u_char *) ps0 + 4;
    if ((u_char *) ps0 >= (u_char *) ps1 + rb->ReadBuffSize) {
        ps0 = (u_char *) ps0 - rb->ReadBuffSize;
    }

    s1 = Stream->len - 4;
    s0 = MIN((u_char *) ps1 + rb->ReadBuffSize - (u_char *) ps0, s1);
    s1 -= s0;

    {
        u_char *pd0;    // our name
        int d0;         // our name
        u_char *pd1;    // our name
        int d1;         // our name
        int len;        // our name

        audioDecBeginPut(&AudioInfo, &pd0, &d0, &pd1, &d1);
        len = copy2area(pd0, d0, pd1, d1, ps0, s0, ps1, s1);
        audioDecEndPut(&AudioInfo, len);
        return len > 0;
    }
}

/*
================
IsReadyOfAudio

Whether the sound can begin. A film without sound can always begin.
================
*/
int IsReadyOfAudio(void)
{
    return IsEnableAudioDecoder() ? IsPresetOfAudioDecoder(&AudioInfo) : 1;
}

/*
================
StartAudio

Begins the sound of the film
================
*/
void StartAudio(void)
{
    if (IsEnableAudioDecoder()) {
        ResumeAudioDecoder(&AudioInfo);
    }
}

/*
================
ResumeAudio

Goes on with the sound after a pause
================
*/
void ResumeAudio(void)
{
    if (IsEnableAudioDecoder()) {
        ResumeAudioDecoder(&AudioInfo);
    }
}

/*
================
PauseAudio

Stops the sound for a pause
================
*/
void PauseAudio(void)
{
    if (IsEnableAudioDecoder()) {
        PauseAudioDecoder(&AudioInfo);
    }
}

/*
================
ResetAudio

Stops the sound and forgets all data
================
*/
void ResetAudio(void)
{
    if (IsEnableAudioDecoder()) {
        ResetAudioDecoder(&AudioInfo);
    }
}

/*
================
SendAudioData

Sends the next sound to the I/O processor
================
*/
void SendAudioData(void)
{
    SendToIopOfAudioDecoder(&AudioInfo);
}

/*
================
OpenAudioDecoder

Gets the buffers here and on the I/O processor, whose size is IopSize, sets the volume, and has the demultiplexer MpegDec call CallbackOfPCM().
Returns 0 if the I/O processor has no memory left.
================
*/
static int OpenAudioDecoder(StAUDIO *AD, void *MpegDec, void *ReadSys, int IopSize)
{
    void *work;

    work = _QmemalignDEB(64, IopSize * 2, "1test/1audio.c", 647);

    AD->state = AU_STATE_INIT;
    AD->hdrCount = 0;
    AD->UaAdsBuff = work;
    AD->AdsBuff = (u_char *) ROUND_UP((int) work, 64);
    AD->SendPoint = 0;
    AD->ReadPoint = 0;
    AD->AdsBuffSize = IopSize * 2;
    AD->TotalReadBytes = 0;
    AD->TotalSendBytes = 0;

    AD->IopBuffSize = IopSize;
    AD->IopLastPos = 0;
    AD->IopPausePos = 0;

    AD->IopBuff = (int) sceSifAllocSysMemory(0, IopSize, NULL);
    if (AD->IopBuff == 0) {
        printf("Cannot allocate IOP memory\n");
        return 0;
    }
    printf("IOP memory 0x%08x(size:%d) is allocated\n", AD->IopBuff, IopSize);

    AD->IopClearData = (int) sceSifAllocSysMemory(0, 2048, NULL);
    if (AD->IopClearData == 0) {
        printf("Cannot allocate IOP memory\n");
        return 0;
    }
    printf("IOP memory 0x%08x(size:%d) is allocated\n", AD->IopClearData, 2048);

    {
        void *zero = _memalignDEB(64, 2048, "1test/1audio.c", 681);    // our name

        memset(zero, 0, 2048);
        SendToIOP(AD->IopClearData, zero, 2048);
        free(zero);
    }

    ChangeMasterVolume(0x3FFF);

    if (IsEnableAudioDecoder()) {
        sceMpegAddStrCallback(MpegDec, sceMpegStrPCM, 0, CallbackOfPCM, ReadSys);
    }

    return 1;
}

/*
================
CloseAudioDecoder

Frees the buffers and turns the volume down
================
*/
static int CloseAudioDecoder(StAUDIO *AD)
{
    sceSifFreeIopHeap((void *) AD->IopBuff);
    sceSifFreeIopHeap((void *) AD->IopClearData);
    ChangeMasterVolume(0);
    QfreeX(AD->UaAdsBuff);
    return 1;
}

/*
================
OpenAudio

Prepares the sound of a film. Video and Read are its decoder and its reading system.
================
*/
void *OpenAudio(void *Video, void *Read)
{
    OpenAudioDecoder(&AudioInfo, Video, Read, 0x6000);
    return &AudioInfo;
}

/*
================
CloseAudio

Ends the sound of the film
================
*/
void CloseAudio(void)
{
    CloseAudioDecoder(&AudioInfo);
}
