// 0esound.c -- sends sound commands to the I/O processor over SIF RPC

#include "common.h"

static void Sync_Init(void);
static void *SendCommand(int Command, int SendSize, int ReceiveSize);
static sceSifClientData Cliant;
static u_int sbuff[64];
static u_int rbuff[64];

/*
================
eeMakeStreamFileName

The name under which the I/O processor finds a file inside of stream.bin: "stream:", its place and its size
================
*/
char *eeMakeStreamFileName(char *OutName, int StreamNum)
{
    sprintf(OutName, "stream:%d,%d,", GetStreemFileLocation(StreamNum), GetStreemFileSize(StreamNum));
    return OutName;
}

/*
================
eePrintSoundBoxInfo

Prints the state of the sound system: the open boxes, its commands, and its memory of the I/O processor and of the sound processor
================
*/
void eePrintSoundBoxInfo(void)
{
    StIF_GetSoundSystemInfo *data;

    data = eeGetSoundSystemInfo();

    printf("USE BOX=%d\n", data->UseBoxCount);
    printf("COMMAND=%d,%x\n", data->Ncommand, data->NowCommand);
    printf("IOP USE=%x\n", data->IopHeapUseSize);
    printf("IOP LEF=%x\n", data->IopHeapLeftSize);
    printf("IOP MAX=%x\n", data->IopHeapLeftMax);
    printf("SPU USE=%x\n", data->SpuHeapUseSize);
    printf("SPU LEF=%x\n", data->SpuHeapLeftSize);
    printf("SPU MAX=%x\n", data->SpuHeapLeftMax);
}

/*
================
Sync_Init

Connects with the sound program on the I/O processor, and waits until it is there
================
*/
static void Sync_Init(void)
{
    sceSifInitRpc(0);
    while (1) {
        int ret = sceSifBindRpc(&Cliant, 0x12346, 0);    // our name

        if (ret != 0) {
            _ASSERT("1test/0esound.c", 125);
        }
        {
            int ii = 10000;

            while (ii--) {
            }
        }
        if (Cliant.serve) {
            break;
        }
    }
}

/*
================
SendCommand

Has the I/O processor carry out a command with what stands in sbuff, waits for that, and returns its answer. The transfer needs sizes that are
multiples of 16, and interrupts.
================
*/
static void *SendCommand(int Command, int SendSize, int ReceiveSize)
{
    int ssize = (SendSize + 15) & ~15;
    int rsize = (ReceiveSize + 15) & ~15;
    int ee = EIntr();

    {
        int ret = sceSifCallRpc(&Cliant, Command, 0, sbuff, ssize, rbuff, rsize, NULL, 0);    // our name

        if (ret != 0) {
            _ASSERT("1test/0esound.c", 158);
        }
    }
    if (!ee) {
        DIntr();
    }
    return rbuff;
}

/*
================
eeGetWaitingCommandCount

How many commands the I/O processor still has to do
================
*/
int eeGetWaitingCommandCount(void)
{
    int *data = SendCommand(SB_CMD_GetWaitingCommandCount, 0, sizeof(int));    // our name

    return *data;
}

/*
================
eeCommandCompleteWait

Waits until the I/O processor has done all commands, and prints the state of the sound system every 64 frames
================
*/
void eeCommandCompleteWait(void)
{
    int ii = 0;

    while (eeGetWaitingCommandCount() > 0) {
        sceGsSyncV(0);
        ii++;
        if ((ii & 0x3F) == 0) {
            eePrintSoundBoxInfo();
        }
    }
}

/*
================
eeOpenSoundSystem

Starts the sound system. The sizes are what it may use of the memory of the I/O processor and of the sound processor.
================
*/
void eeOpenSoundSystem(int IopMemorySize, int SpuMemorySize, int TickTime)
{
    StIF_OpenSoundSystem *data = (StIF_OpenSoundSystem *) sbuff;

    Sync_Init();
    data->IopMemSize = IopMemorySize;
    data->SpuMemSize = SpuMemorySize;
    data->TickTime = TickTime;
    SendCommand(SB_CMD_OpenSoundSystem, sizeof(StIF_OpenSoundSystem), 0);
}

/*
================
eeCloseSoundSystem

Ends the sound system. Nothing in the game calls it.
================
*/
void eeCloseSoundSystem(void)
{
    SendCommand(SB_CMD_CloseSoundSystem, 0, 0);
}

/*
================
eeOpenSoundBoxMIDI

Loads a file with MIDI into a sound box
================
*/
void eeOpenSoundBoxMIDI(int BoxNum, char *FileName)
{
    StIF_OpenSoundBoxMIDI *data = (StIF_OpenSoundBoxMIDI *) sbuff;
    int ssize = sizeof(StIF_OpenSoundBoxMIDI) + strlen(FileName) + 1;

    data->BoxNum = BoxNum;
    strcpy(data->FileName, FileName);
    SendCommand(SB_CMD_OpenSoundBoxMIDI, ssize, 0);
}

/*
================
eeOpenSoundBoxSTREAM

Prepares a sound box for the stream FileName when all earlier commands are done
================
*/
void eeOpenSoundBoxSTREAM(int BoxNum, char *FileName)
{
    StIF_OpenSoundBoxSTREAM *data = (StIF_OpenSoundBoxSTREAM *) sbuff;
    int ssize = sizeof(StIF_OpenSoundBoxSTREAM) + strlen(FileName) + 1;

    eeCommandCompleteWait();
    data->BoxNum = BoxNum;
    strcpy(data->FileName, FileName);
    SendCommand(SB_CMD_OpenSoundBoxSTREAM, ssize, 0);
}

/*
================
eePlaySoundBox

Starts playing entry Number in sound box BoxNum at Volume
================
*/
void eePlaySoundBox(int BoxNum, int Number, int Volume)
{
    StIF_PlaySoundBox *data = (StIF_PlaySoundBox *) sbuff;

    data->BoxNum = BoxNum;
    data->Number = Number;
    data->Volume = Volume;
    SendCommand(SB_CMD_PlaySoundBox, sizeof(StIF_PlaySoundBox), 0);
}

/*
================
eePauseSoundBox

Pauses playback on sound box BoxNum
================
*/
void eePauseSoundBox(int BoxNum)
{
    StIF_PauseSoundBox *data = (StIF_PauseSoundBox *) sbuff;    // our name

    data->BoxNum = BoxNum;
    SendCommand(SB_CMD_PauseSoundBox, sizeof(StIF_PauseSoundBox), 0);
}

/*
================
eeStartSoundBox

Resumes playback on sound box BoxNum
================
*/
void eeStartSoundBox(int BoxNum)
{
    StIF_StartSoundBox *data = (StIF_StartSoundBox *) sbuff;    // our name

    data->BoxNum = BoxNum;
    SendCommand(SB_CMD_StartSoundBox, sizeof(StIF_StartSoundBox), 0);
}

/*
================
eeStopSoundBox

Stops playback on sound box BoxNum
================
*/
void eeStopSoundBox(int BoxNum)
{
    StIF_StopSoundBox *data = (StIF_StopSoundBox *) sbuff;    // our name

    data->BoxNum = BoxNum;
    SendCommand(SB_CMD_StopSoundBox, sizeof(StIF_StopSoundBox), 0);
}

/*
================
eeCloseSoundBox

Closes a sound box when all earlier commands are done
================
*/
void eeCloseSoundBox(int BoxNum)
{
    StIF_CloseSoundBox *data = (StIF_CloseSoundBox *) sbuff;

    eeCommandCompleteWait();
    data->BoxNum = BoxNum;
    SendCommand(SB_CMD_CloseSoundBox, sizeof(StIF_CloseSoundBox), 0);
}

/*
================
eeGetSoundBoxFlag

What a sound box is doing, a bit for each state. 0x20 says that the sound has ended
================
*/
int eeGetSoundBoxFlag(int BoxNum)
{
    StIF_GetSoundBoxFlag *data = (StIF_GetSoundBoxFlag *) sbuff;    // our name

    data->BoxNum = BoxNum;
    return *(int *) SendCommand(SB_CMD_GetSoundBoxFlag, sizeof(StIF_GetSoundBoxFlag), sizeof(int));
}

/*
================
eeEntryStreamFile

Says which file the names of eeMakeStreamFileName() are inside of
================
*/
void eeEntryStreamFile(char *FileName)
{
    StIF_EntryStreamFile *data = (StIF_EntryStreamFile *) sbuff;
    int ssize = sizeof(StIF_EntryStreamFile) + strlen(FileName) + 1;

    strcpy(data->FileName, FileName);
    SendCommand(SB_CMD_EntryStreamFile, ssize, 0);
}

/*
================
eeSetSoundBoxVolume

Sets the volume of sound box BoxNum to Volume
================
*/
void eeSetSoundBoxVolume(int BoxNum, int Volume)
{
    StIF_SetSoundBoxVolume *data = (StIF_SetSoundBoxVolume *) sbuff;

    data->BoxNum = BoxNum;
    data->Volume = Volume;
    SendCommand(SB_CMD_SetSoundBoxVolume, sizeof(StIF_SetSoundBoxVolume), 0);
}

/*
================
eeSetSoundBoxPitch

Sets the pitch of sound box BoxNum to Pitch. Nothing in the game calls it.
================
*/
void eeSetSoundBoxPitch(int BoxNum, int Pitch)
{
    StIF_SetSoundBoxPitch *data = (StIF_SetSoundBoxPitch *) sbuff;

    data->BoxNum = BoxNum;
    data->Pitch = Pitch;
    SendCommand(SB_CMD_SetSoundBoxPitch, sizeof(StIF_SetSoundBoxPitch), 0);
}

/*
================
eeSetDefaultVolume

Sets the default playback volumes for stream, MIDI, and voice sound boxes. Nothing in the game calls it.
================
*/
void eeSetDefaultVolume(int StreamVOLUME, int MidiVOLUME, int VoiceVOLUME)
{
    StIF_SetDefaultVolume *data = (StIF_SetDefaultVolume *) sbuff;

    data->StreamVOLUME = StreamVOLUME;
    data->MidiVOLUME = MidiVOLUME;
    data->VoiceVOLUME = VoiceVOLUME;
    SendCommand(SB_CMD_SetDefaultVolume, sizeof(StIF_SetDefaultVolume), 0);
}

/*
================
eeSetStreambufferSize

Sets the IOP read buffer sizes for stereo and mono streams and the mono SPU buffer size. Nothing in the game calls it.
================
*/
void eeSetStreambufferSize(int ReadbuffersizeStereo, int ReadbuffersizeMono, int SpubuffersizeMono)
{
    StIF_SetStreambufferSize *data = (StIF_SetStreambufferSize *) sbuff;

    data->ReadStereo = ReadbuffersizeStereo;
    data->ReadMono = ReadbuffersizeMono;
    data->SpuMono = SpubuffersizeMono;
    SendCommand(SB_CMD_SetStreambufferSize, sizeof(StIF_SetStreambufferSize), 0);
}

/*
================
eeOpenSoundBoxVOICE

Loads a file with voices into a sound box when all earlier commands are done
================
*/
void eeOpenSoundBoxVOICE(int BoxNum, char *FileName)
{
    StIF_OpenSoundBoxVOICE *data = (StIF_OpenSoundBoxVOICE *) sbuff;
    int ssize = sizeof(StIF_OpenSoundBoxVOICE) + strlen(FileName) + 1;

    eeCommandCompleteWait();
    data->BoxNum = BoxNum;
    strcpy(data->FileName, FileName);
    SendCommand(SB_CMD_OpenSoundBoxVOICE, ssize, 0);
}

/*
================
eePlaySoundBoxVOICE

Starts playing voice entry Number in sound box BoxNum on Channel at Volume and Pitch
================
*/
void eePlaySoundBoxVOICE(int BoxNum, int Number, int Channel, int Volume, int Pitch)
{
    StIF_PlaySoundBoxVOICE *data = (StIF_PlaySoundBoxVOICE *) sbuff;

    data->BoxNum = BoxNum;
    data->Channel = Channel;
    data->Number = Number;
    data->Volume = Volume;
    data->Pitch = Pitch;
    SendCommand(SB_CMD_PlaySoundBoxVOICE, sizeof(StIF_PlaySoundBoxVOICE), 0);
}

/*
================
eeSetMasterVolume

Sets the volume of all sounds at the second core of the sound processor. The first always gets the full volume.
================
*/
void eeSetMasterVolume(short VolumeL, short VolumeR)
{
    StIF_SetMasterVolume *data = (StIF_SetMasterVolume *) sbuff;

    data->Volume0R = 0x3FFF;
    data->Volume0L = 0x3FFF;
    data->Volume1R = VolumeR;
    data->Volume1L = VolumeL;
    SendCommand(SB_CMD_SetMasterVolume, sizeof(StIF_SetMasterVolume), 0);
}

/*
================
eeSetHSynReserv

Reserves voices of the two cores of the sound processor, a bit for each
================
*/
void eeSetHSynReserv(int Core0, int Core1)
{
    StIF_SetHSynReserv *data = (StIF_SetHSynReserv *) sbuff;

    data->Core0 = Core0;
    data->Core1 = Core1;
    SendCommand(SB_CMD_SetHSynReserv, sizeof(StIF_SetHSynReserv), 0);
}

/*
================
eeIsPlayendSoundBoxVOICE

Returns non-zero when playback on voice sound box BoxNum has ended, and 0 otherwise
================
*/
int eeIsPlayendSoundBoxVOICE(int BoxNum)
{
    StIF_IsPlayendSoundBoxVOICE *data = (StIF_IsPlayendSoundBoxVOICE *) sbuff;    // our name

    data->BoxNum = BoxNum;
    return *(int *) SendCommand(SB_CMD_IsPlayendSoundBoxVOICE, sizeof(StIF_IsPlayendSoundBoxVOICE), sizeof(int));
}

/*
================
eeGetSoundSystemInfo

The state of the sound system, in the buffer that the next command overwrites
================
*/
StIF_GetSoundSystemInfo *eeGetSoundSystemInfo(void)
{
    StIF_GetSoundSystemInfo *data = SendCommand(SB_CMD_GetSoundSystemInfo, 0, sizeof(StIF_GetSoundSystemInfo));    // our name

    return data;
}
