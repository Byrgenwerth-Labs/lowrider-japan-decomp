// 1movie.c -- plays a film: the loop that keeps the parts of it going, and what the player can do meanwhile
//
// The parts: 1mvread.c reads the file, 1vin.c, 1video.c and 1vout.c decode the pictures, 1audio.c has the sound, and 1mvdraw.c draws.

#include "common.h"

static int IsPauseMode(void);
static void ChangePauseMode(void);
static int IsPauseButton(void);
static void SetPauseButton(void);
static void ResetPauseButton(void);
static int IsExitButton(void);
static void SetExitButton(void);
static void VSyncCallback(void);
static int IsMvVSync(void);
static void ResetMvVSync(void);
static int ExMovie(void);
static void OpenMovie(char *FName, void *Callback);
static void CloseMovie(void);
static StMOVIE MovieInfo;

/*
================
IsPauseMode

Whether the film stands still
================
*/
static int IsPauseMode(void)
{
    return MovieInfo.is_pause;
}

/*
================
ChangePauseMode

Stops the film or lets it go on
================
*/
static void ChangePauseMode(void)
{
    if (MovieInfo.is_pause) {
        MovieInfo.is_pause = 0;
    } else {
        MovieInfo.is_pause = 1;
    }
}

/*
================
IsPauseButton

Whether a pause, or its end, has been asked for
================
*/
static int IsPauseButton(void)
{
    return MovieInfo.is_pause_button;
}

/*
================
SetPauseButton

Asks for a pause, or for its end
================
*/
static void SetPauseButton(void)
{
    MovieInfo.is_pause_button = 1;
}

/*
================
ResetPauseButton

Forgets that
================
*/
static void ResetPauseButton(void)
{
    MovieInfo.is_pause_button = 0;
}

/*
================
IsExitButton

Whether the end of the film has been asked for
================
*/
static int IsExitButton(void)
{
    return MovieInfo.is_exit_button;
}

/*
================
SetExitButton

Asks for the end of the film, and for that of a pause
================
*/
static void SetExitButton(void)
{
    if (IsPauseMode()) {
        SetPauseButton();
    }
    MovieInfo.is_exit_button = 1;
}

/*
================
VSyncCallback

Called with every picture of the screen: counts it
================
*/
static void VSyncCallback(void)
{
    MovieInfo.is_vsync++;
}

/*
================
IsMvVSync

Returns how many pictures of the screen there were since the last ResetMvVSync()
================
*/
static int IsMvVSync(void)
{
    return MovieInfo.is_vsync;
}

/*
================
ResetMvVSync

Begins to count anew
================
*/
static void ResetMvVSync(void)
{
    MovieInfo.is_vsync = 0;
}

/*
================
RequestExitOfMovie

For the rest of the game: asks for the end of the film
================
*/
void RequestExitOfMovie(void)
{
    SetExitButton();
}

/*
================
RequestPauseOfMovie

For the rest of the game: asks for a pause, or for its end
================
*/
void RequestPauseOfMovie(void)
{
    SetPauseButton();
}

/*
================
copy2area

Copies two pieces into two places that follow each other, as in a ring buffer. Returns how many bytes these were, or 0 if there was no room for all.
================
*/
int copy2area(u_char *Dest0, int DSize0, u_char *Dest1, int DSize1, u_char *Source0, int SSize0, u_char *Source1, int SSize1)
{
    if (DSize0 + DSize1 < SSize0 + SSize1) {
        return 0;
    }
    if (SSize0 >= DSize0) {
        memcpy(Dest0, Source0, DSize0);
        memcpy(Dest1, Source0 + DSize0, SSize0 - DSize0);
        memcpy(Dest1 + SSize0 - DSize0, Source1, SSize1);
    } else if (SSize1 >= DSize0 - SSize0) {
        memcpy(Dest0, Source0, SSize0);
        memcpy(Dest0 + SSize0, Source1, DSize0 - SSize0);
        memcpy(Dest1, Source1 + DSize0 - SSize0, SSize0 + SSize1 - DSize0);
    } else {
        memcpy(Dest0, Source0, SSize0);
        memcpy(Dest0 + SSize0, Source1, SSize1);
    }
    return SSize0 + SSize1;
}

/*
================
ThreadChange

Lets another thread of the same priority work
================
*/
void ThreadChange(void)
{
    RotateThreadReadyQueue(3);
}

/*
================
ExMovie

Plays the film: reads, hands what was read to the demultiplexer, sends the sound, and begins to show pictures when there are enough. Pauses and an
end that is asked for count only after the first ten pictures. At the end it waits until all is decoded. Returns 1.
================
*/
static int ExMovie(void)
{
    StVideoDec *vd = MovieInfo.Video;
    StMvREAD *rb = MovieInfo.Read;
    int readrest;
    int writerest;
    int is_started;

    writerest = GetFileSizeOfRdSystem(rb);
    is_started = 0;
    readrest = writerest;

    while (IsPauseMode() || (writerest > 4 && GetStateOfVideoDecode(vd) != VD_STATE_END)) {
        if (vd->mpeg.frameCount > 10) {
            if (IsPauseButton()) {
                if (IsPauseMode()) {
                    StartMvDraw(1);
                    ResumeAudio();
                } else {
                    EndMvDraw();
                    PauseAudio();
                }
                ChangePauseMode();
                ResetPauseButton();
            }
            if (IsExitButton()) {
                AbortVideo();
            }
        }

        if (readrest > 0) {
            int size = ReadOneUnitOfRdSystem(rb);    // our name

            readrest -= size;
        }
        ThreadChange();

        writerest -= DemuxOfRdSystem(rb, vd);
        SendAudioData();

        if (!is_started && IsFullOfVoSystem(MovieInfo.Vout) && IsReadyOfAudio()) {
            is_started = 1;
            StartMvDraw(1);
            StartAudio();
        }

        if (IsMvVSync()) {
            if (MovieInfo.Callback) {
                (*MovieInfo.Callback)();
            }
            ResetMvVSync();
        }
    }

    while (!FlushOfVideoDecoder(vd)) {
        ThreadChange();
    }
    while (!IsFlushedOfVideoDecoder(vd) && GetStateOfVideoDecode(vd) != VD_STATE_END) {
        ThreadChange();
    }

    EndMvDraw();
    ResetAudio();
    return 1;
}

/*
================
OpenMovie

Opens the film and gets everything ready that it needs. Callback is called once for each picture of the screen, or NULL.
================
*/
static void OpenMovie(char *FName, void *Callback)
{
    InitialMvDraw();
    FlushCache(WRITEBACK_DCACHE);

    *D_CTRL |= 0x03;
    *D_STAT = 1 << DMAC_GIF;

    MovieInfo.Callback = Callback;
    MovieInfo.Read = OpenMvReadSystem(FName);
    MovieInfo.Vin = OpenViSystem();
    MovieInfo.Vout = OpenVoSystem();
    MovieInfo.Video = OpenVideo(MovieInfo.Read, MovieInfo.Vin, MovieInfo.Vout);
    MovieInfo.Audio = OpenAudio(MovieInfo.Video, MovieInfo.Read);

    MovieInfo.is_pause = 0;
    ResetPauseButton();
    MovieInfo.is_exit_button = 0;

    OpenVideoThread();
    OpenHandlerOfVblank(MovieInfo.Vout, VSyncCallback);
    OpenHandlerOfDmaTransferEnd();
}

/*
================
CloseMovie

Ends all that again
================
*/
static void CloseMovie(void)
{
    CloseVideoThread();
    CloseHandlerOfDmaTransferEnd();
    CloseHandlerOfVblank();

    CloseVideo();
    CloseAudio();

    CloseVoSystem();
    CloseViSystem();
    CloseMvReadSystem();
}

/*
================
movie

Plays the film FName from beginning to end. Callback is called once for each picture of the screen, or NULL.
================
*/
u_int movie(char *FName, void *Callback)
{
    OpenMovie(FName, Callback);
    ExMovie();
    CloseMovie();
    return MovieInfo.ret;
}
