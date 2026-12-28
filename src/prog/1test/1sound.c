// 1sound.c -- sound boxes for streams, MIDI and voices, and setup of the sound system

#include "common.h"

static char *Number2StreamName(int Number);

/*
================
Number2StreamName

The stream file name for entry Number in stream.bin, in a buffer that the next call overwrites
================
*/
static char *Number2StreamName(int Number)
{
    static char fname[128];

    eeMakeStreamFileName(fname, Number);
    return fname;
}

/*
================
OpenSoundBoxStream

Prepares a box for a stream out of stream.bin when all earlier commands are done
================
*/
void OpenSoundBoxStream(int BoxNum, int Number)
{
    eeOpenSoundBoxSTREAM(BoxNum, Number2StreamName(Number));
}

/*
================
CloseSoundBoxStream

Closes a stream's box when all earlier commands are done
================
*/
void CloseSoundBoxStream(int BoxNum)
{
    eeCloseSoundBox(BoxNum);
}

/*
================
PlaySoundBoxStream

Plays the stream of a box
================
*/
void PlaySoundBoxStream(int BoxNum, int Number, int Volume)
{
    eePlaySoundBox(BoxNum, Number, Volume);
}

/*
================
PauseSoundBoxStream

Lets the stream of a box pause
================
*/
void PauseSoundBoxStream(int BoxNum)
{
    eePauseSoundBox(BoxNum);
}

/*
================
StopSoundBoxStream

Stops the stream of a box
================
*/
void StopSoundBoxStream(int BoxNum)
{
    eeStopSoundBox(BoxNum);
}

/*
================
StartSoundBoxStream

Goes on with the stream of a box after a pause
================
*/
void StartSoundBoxStream(int BoxNum)
{
    eeStartSoundBox(BoxNum);
}

/*
================
SetSoundBoxVolumeStream

Sets the volume of a stream's box. Nothing in the game calls it.
================
*/
void SetSoundBoxVolumeStream(int BoxNum, int Volume)
{
    eeSetSoundBoxVolume(BoxNum, Volume);
}

/*
================
IsPlayEndOfSoundBoxStream

Has the stream of a box ended?
================
*/
int IsPlayEndOfSoundBoxStream(int BoxNum)
{
    int flag = eeGetSoundBoxFlag(BoxNum);    // our name

    return flag & 0x20;
}

/*
================
OpenSoundBoxMIDI

Loads a MIDI file out of stream.bin into a box
================
*/
void OpenSoundBoxMIDI(int BoxNum, int Number)
{
    eeOpenSoundBoxMIDI(BoxNum, Number2StreamName(Number));
}

/*
================
CloseSoundBoxSE

Closes a box with MIDI or sound effects when all earlier commands are done
================
*/
void CloseSoundBoxSE(int BoxNum)
{
    eeCloseSoundBox(BoxNum);
}

/*
================
PauseSoundBoxMIDI

Lets the MIDI of a box pause
================
*/
void PauseSoundBoxMIDI(int BoxNum)
{
    eePauseSoundBox(BoxNum);
}

/*
================
StopSoundBoxMIDI

Stops the MIDI of a box
================
*/
void StopSoundBoxMIDI(int BoxNum)
{
    eeStopSoundBox(BoxNum);
}

/*
================
StartSoundBoxMIDI

Goes on with the MIDI of a box after a pause
================
*/
void StartSoundBoxMIDI(int BoxNum)
{
    eeStartSoundBox(BoxNum);
}

/*
================
PlaySoundBoxMIDI

Plays sound SeNum of the MIDI file in a box
================
*/
void PlaySoundBoxMIDI(int BoxNum, int SeNum, int Volume)
{
    eePlaySoundBox(BoxNum, SeNum, Volume);
}

/*
================
SetSoundBoxVolumeMIDI

Sets the volume of a MIDI box
================
*/
void SetSoundBoxVolumeMIDI(int BoxNum, int Volume)
{
    eeSetSoundBoxVolume(BoxNum, Volume);
}

/*
================
IsPlayEndOfSoundBoxMIDI

Has the MIDI of a box ended?
================
*/
int IsPlayEndOfSoundBoxMIDI(int BoxNum)
{
    int flag = eeGetSoundBoxFlag(BoxNum);    // our name

    return flag & 0x20;
}

/*
================
OpenSoundBoxVOICE

Loads a file with voices out of stream.bin into a box when all earlier commands are done
================
*/
void OpenSoundBoxVOICE(int BoxNum, int Number)
{
    eeOpenSoundBoxVOICE(BoxNum, Number2StreamName(Number));
}

/*
================
CloseSoundBoxVOICE

Closes a box with voices when all earlier commands are done. Nothing in the game calls it.
================
*/
void CloseSoundBoxVOICE(int BoxNum)
{
    eeCloseSoundBox(BoxNum);
}

/*
================
PauseSoundBoxVOICE

Lets the voice of a box pause. Nothing in the game calls it.
================
*/
void PauseSoundBoxVOICE(int BoxNum)
{
    eePauseSoundBox(BoxNum);
}

/*
================
StopSoundBoxVOICE

Stops the voice of a box. Nothing in the game calls it.
================
*/
void StopSoundBoxVOICE(int BoxNum)
{
    eeStopSoundBox(BoxNum);
}

/*
================
StartSoundBoxVOICE

Goes on with the voice of a box after a pause. Nothing in the game calls it.
================
*/
void StartSoundBoxVOICE(int BoxNum)
{
    eeStartSoundBox(BoxNum);
}

/*
================
PlaySoundBoxVOICE

Plays voice Number of the file in a box
================
*/
void PlaySoundBoxVOICE(int BoxNum, int Number, int Channel, int Volume, int Pitch)
{
    eePlaySoundBoxVOICE(BoxNum, Number, Channel, Volume, Pitch);
}

/*
================
IsPlayEndOfSoundBoxVOICE

Has the voice of a box ended?
================
*/
int IsPlayEndOfSoundBoxVOICE(int BoxNum)
{
    int flag = eeIsPlayendSoundBoxVOICE(BoxNum);    // our name

    return flag;
}

/*
================
PrintSoundBoxInfo

Prints the state of the sound system. Nothing in the game calls it.
================
*/
void PrintSoundBoxInfo(void)
{
    eePrintSoundBoxInfo();
}

/*
================
OpenSoundBoxSystem

Starts the sound processor and the sound system, and says that the files of the streams are in stream.bin
================
*/
void OpenSoundBoxSystem(void)
{
    int ii;

    sceSdRemoteInit();
    sceSdRemote(1, rSdInit, SD_INIT_COLD);

    for (ii = 0; ii < 2; ii++) {
        sceSdEffectAttr r_attr;    // our name

        sceSdRemote(1, rSdSetAddr, ii | SD_A_EEA, 0x1FFFFF - ii * 0x8000);

        r_attr.depth_L = 0;
        r_attr.depth_R = 0;
        r_attr.mode = SD_REV_MODE_HALL | SD_REV_MODE_CLEAR_WA;
        sceSdRemote(1, rSdSetEffectAttr, ii, &r_attr);
        sceSdRemote(1, rSdSetCoreAttr, ii | SD_C_EFFECT_ENABLE, 0);

        sceSdRemote(1, rSdSetParam, ii | SD_P_EVOLL, 0x3FFF);
        sceSdRemote(1, rSdSetParam, ii | SD_P_EVOLR, 0x3FFF);
        sceSdRemote(1, rSdSetParam, ii | SD_P_MVOLL, 0x3FFF);
        sceSdRemote(1, rSdSetParam, ii | SD_P_MVOLR, 0x3FFF);
    }

    sceSifInitIopHeap();
    eeOpenSoundSystem(0xA0000, 0x1D0000, 4167);
    eeSetHSynReserv(6, 0x3FFFF);
    {
        char fname[128];    // our name

        MakeFileName(fname, "stream.bin", gFsDefaultMedia);
        eeEntryStreamFile(fname);
    }
    {
        int ii = 0x1000;

        while (ii--) {
        }
    }
}

/*
================
GetSoundBoxFlag

What a box is doing, a bit for each state. Nothing in the game calls it.
================
*/
int GetSoundBoxFlag(int BoxNum)
{
    return eeGetSoundBoxFlag(BoxNum);
}

/*
================
WaitCompleteOfSoundBox

Waits until all sound commands are done
================
*/
void WaitCompleteOfSoundBox(void)
{
    sceGsSyncV(0);
    eeCommandCompleteWait();
}

/*
================
GetCommandCountOfSoundBox

How many sound commands are still to be done
================
*/
int GetCommandCountOfSoundBox(void)
{
    return eeGetWaitingCommandCount();
}

/*
================
SetSoundMasterVolume

Sets the volume of all sounds
================
*/
void SetSoundMasterVolume(short VolumeR, short VolumeL)
{
    eeSetMasterVolume(VolumeR, VolumeL);    // BUG: this one takes the left volume first. All calls give both the same
}

