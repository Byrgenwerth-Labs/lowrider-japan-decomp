// 1xmovie.c -- how the rest of the game plays a film

#include "common.h"

/*
================
FileNumberToMovie

Plays the film with the number FileNum. Callback is called once for each picture of the screen. The sounds and the events of the game end before that,
and the screen and the volume are set anew afterwards.
================
*/
void FileNumberToMovie(void *Callback, int FileNum)
{
    char *nm = NumberToFileName(FileNum);

    CloseAllSnd();
    Event_init();
    ChangeThreadPriority(GetThreadId(), 3);

    EnableAudioDecoder();
    movie(nm, Callback);
    DisableAudioDecoder();

    Event_forthFree();
    sceDmaReset(1);
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FRAME);
    SetMasterVolume(tTitleSaveGame.config.Master_Volume * 16383 / 20);
}
