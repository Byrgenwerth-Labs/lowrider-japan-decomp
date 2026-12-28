// 1sndsub.c -- the sounds of the game: music, effects, voices and their volumes
//
// A sound is named by one number, its code: the number of the sound (0x3F), its volume (0x3FC0), a bit that says that the channel is given (0x4000),
// the block that it comes from (0x3F0000, an index of SE_BLOCK_TABLE), and that channel (0x3C00000). Blocks are loaded into buffers of sound boxes;
// the upper byte of a box's number is that of the buffer. The music has the box 0x2000 as MIDI and 0x2100 as a stream, and only one of the two at a time.

#include "common.h"

static void WaitVsyncN(int nn);
static int Code2ReqestNum(int Code);
static int Code2Volume(int Code);
static int Code2TableNum(int Code);
static void OpenMidiBLOCK(int TableNum);
static void OpenVoiceBLOCK(int TableNum);
static void CloseSndBLOCK(int BuffNum);
static int FindBoxNumberOfCode(int Code);
static void CloseGameMC(void);
static void OpenSndKanseiManager(void);
static void CloseSndKanseiManager(void);
static void ExSndKanseiManager(void);
static void OpenSndCarSeManager(void);
static void CloseSndCarSeManager(void);
static void ExSndCarSeManager(void);
static StSNDINFO SndINFO = { 0, 1, 4096, 4096, -1, 0, 0, 0, 0, { 0 }, { 0 }, { { 0 } }, 0, 0, 0, 0, 0 };
static StSEBLOCK SE_BLOCK_TABLE[] = {
    { 0x0080, 4, snMIDI_SYSTEM_SE_HSB, 1 },
    { 0x0300, 8, snMIDI_CAR_SE_HSB, 9 },
    { 0x0400, 1, snMIDI_HALL_SE_HSB, 25 },
    { 0x0500, 3, snMIDI_HALL_SE_HSB, 27 },
    { 0x0600, 1, snMIDI_VOICE_A_HSB, 33 },
    { 0x0600, 1, snMIDI_VOICE_B_HSB, 33 },
    { 0x0600, 1, snMIDI_VOICE_C_HSB, 33 },
    { 0x0600, 1, snMIDI_VOICE_D_HSB, 33 },
    { 0x0600, 1, snMIDI_VOICE_E_HSB, 33 },
    { 0x0700, 4, snMIDI_IVENT_SE_HSB, 1 }
};
static int BGM_BLOCK_TABLE[] = {
    snMIDI_M26_HSB, snMIDI_M27_HSB, snMIDI_M28_HSB, snMIDI_M29_HSB,
    snMIDI_M30_HSB, snMIDI_M31_HSB, snMIDI_M32_HSB, snMIDI_M33_HSB,
    snMIDI_M34_HSB, snMIDI_M35_HSB, snMIDI_M36_HSB
};
static int STR_BLOCK_TABLE[] = {
    snSTREAM_M01_HSF, snSTREAM_M02_HSF, snSTREAM_M03_HSF, snSTREAM_M04_HSF,
    snSTREAM_M05_HSF, snSTREAM_M06_HSF, snSTREAM_M07_HSF, snSTREAM_M08_HSF,
    snSTREAM_M09_HSF, snSTREAM_M10_HSF, snSTREAM_M11_HSF, snSTREAM_M12_HSF,
    snSTREAM_M13_HSF, snSTREAM_M14_HSF, snSTREAM_M15_HSF, snSTREAM_M16_HSF,
    snSTREAM_M17_HSF, snSTREAM_M18_HSF, snSTREAM_M20_HSF
};

/*
================
WaitVsyncN

Waits for nn vertical syncs. Nothing in the game calls it.
================
*/
static void WaitVsyncN(int nn)
{
    while (nn-- != 0) {
        sceGsSyncV(0);
    }
}

/*
================
Code2Channel

The channel in a sound's code
================
*/
int Code2Channel(int Code)
{
    return (Code >> 22) & 0xF;
}

/*
================
Code2ReqestNum

The number of the sound in its code
================
*/
static int Code2ReqestNum(int Code)
{
    return Code & 0x3F;
}

/*
================
Code2Volume

The volume in a sound's code
================
*/
static int Code2Volume(int Code)
{
    return Code & 0x3FC0;
}

/*
================
Code2TableNum

The block in a sound's code
================
*/
static int Code2TableNum(int Code)
{
    return (Code >> 16) & 0x3F;
}

/*
================
OpenMidiBLOCK

Loads a block of MIDI sounds into its boxes, unless it is there
================
*/
static void OpenMidiBLOCK(int TableNum)
{
    int bb = SE_BLOCK_TABLE[TableNum].BoxNum;
    int bn = SE_BLOCK_TABLE[TableNum].BoxNum >> 8;

    printf("Open MIDI Block[%d][%d]", SndINFO.BlockTableNum[bn], TableNum);
    if (TableNum != SndINFO.BlockTableNum[bn]) {
        int fn = SE_BLOCK_TABLE[TableNum].FileNum;
        int max = SE_BLOCK_TABLE[TableNum].MaxChan;
        int ii;

        for (ii = 0; ii < max; ii++) {
            OpenSoundBoxMIDI(bb + ii, fn);
            SndINFO.ReqBuff[bn][ii] = -1;
        }
        printf("..ok");
        SndINFO.ReqPointer[bn] = 0;
        SndINFO.BlockTableNum[bn] = TableNum;
    }
    printf("\n");
}

/*
================
OpenVoiceBLOCK

Loads a block of voices into its boxes, unless it is there
================
*/
static void OpenVoiceBLOCK(int TableNum)
{
    int bb = SE_BLOCK_TABLE[TableNum].BoxNum;
    int bn = SE_BLOCK_TABLE[TableNum].BoxNum >> 8;

    printf("Open VOICE Block[%d][%d]", SndINFO.BlockTableNum[bn], TableNum);
    if (TableNum != SndINFO.BlockTableNum[bn]) {
        int fn = SE_BLOCK_TABLE[TableNum].FileNum;
        int max = SE_BLOCK_TABLE[TableNum].MaxChan;
        int ii;

        for (ii = 0; ii < max; ii++) {
            OpenSoundBoxVOICE(bb + ii, fn);
            SndINFO.ReqBuff[bn][ii] = -1;
        }
        printf("..ok");
        SndINFO.ReqPointer[bn] = 0;
        SndINFO.BlockTableNum[bn] = TableNum;
    }
    printf("\n");
}

/*
================
CloseSndBLOCK

Closes the boxes of the block that is loaded in this buffer
================
*/
static void CloseSndBLOCK(int BuffNum)
{
    int tn = SndINFO.BlockTableNum[BuffNum];

    printf("Close Sound Block[%d]", tn);
    if (tn >= 0) {
        int bb = SE_BLOCK_TABLE[tn].BoxNum;
        int max = SE_BLOCK_TABLE[tn].MaxChan;
        int ii;

        for (ii = 0; ii < max; ii++) {
            CloseSoundBoxSE(bb + ii);
        }
        printf("..ok");
        SndINFO.BlockTableNum[BuffNum] = -1;
    }
    printf("\n");
}

/*
================
OpenSndBGM

Loads music, unless it is there. The stream ends.
================
*/
void OpenSndBGM(int Code)
{
    int rn = Code2ReqestNum(Code);    // our name
    int vol = Code2Volume(Code);      // our name
    int fn = BGM_BLOCK_TABLE[rn];

    printf("Open BGM[%d][%d]", SndINFO.BgmFileNum, fn);
    if (fn != SndINFO.BgmFileNum) {
        SndINFO.BgmFileNum = fn;
        SndINFO.BgmVolume = vol;
        CloseSndStream();
        OpenSoundBoxMIDI(0x2000, fn);
        printf("..open");
    }
    printf("\n");
}

/*
================
OpenWaitSndBGM

Loads music and waits for it
================
*/
void OpenWaitSndBGM(int Code)
{
    OpenSndBGM(Code);
    WaitCompleteOfSoundBox();
}

/*
================
CloseSndBGM

Closes the music
================
*/
void CloseSndBGM(void)
{
    printf("Close BGM[%d]", SndINFO.BgmFileNum);
    if (SndINFO.BgmFileNum != 0) {    // BUG: also true without music, which is -1. Music has the numbers 4 to 14
        SndINFO.BgmFileNum = -1;
        CloseSoundBoxSE(0x2000);
        printf("..ok");
    }
    printf("\n");
}

/*
================
PlaySndBGM

Plays the music that is loaded
================
*/
void PlaySndBGM(void)
{
    float vol = SndINFO.BgmVolume * SndINFO.BgmBaseVolume / 4096;

    printf("Play BGM[%x]", (int) vol);
    PlaySoundBoxMIDI(0x2000, 0, (int) vol);
    printf("..ok\n");
}

/*
================
PauseSndBGM

Lets the music pause
================
*/
void PauseSndBGM(void)
{
    printf("Pause BGM");
    PauseSoundBoxMIDI(0x2000);
    sceGsSyncV(0);
    printf("..ok\n");
}

/*
================
StopSndBGM

Stops the music. Nothing in the game calls it.
================
*/
void StopSndBGM(void)
{
    StopSoundBoxMIDI(0x2000);
}

/*
================
StartSndBGM

Goes on with the music after a pause. Nothing in the game calls it.
================
*/
void StartSndBGM(void)
{
    StartSoundBoxMIDI(0x2000);
}

/*
================
OpenPlaySndBGM

Loads music and plays it
================
*/
void OpenPlaySndBGM(int Code)
{
    OpenSndBGM(Code);
    PlaySndBGM();
}

/*
================
OpenPlayWaitSndBGM

Loads music, waits for it and plays it
================
*/
void OpenPlayWaitSndBGM(int Code)
{
    OpenWaitSndBGM(Code);
    PlaySndBGM();
}

/*
================
CloseAllSndBLOCK

Closes all blocks but that of buffer 0, the system sounds
================
*/
void CloseAllSndBLOCK(void)
{
    int ii;

    for (ii = 1; ii < 16; ii++) {
        CloseSndBLOCK(ii);
    }
}

/*
================
OpenSndSE

Loads a block of sound effects
================
*/
void OpenSndSE(int TableNum)
{
    OpenMidiBLOCK(TableNum);
}

/*
================
OpenWaitSndSE

Loads a block of sound effects and waits for it. Nothing in the game calls it.
================
*/
void OpenWaitSndSE(int TableNum)
{
    OpenSndSE(TableNum);
    WaitCompleteOfSoundBox();
}

/*
================
CloseSndSE

Closes a block of sound effects
================
*/
void CloseSndSE(int TableNum)
{
    int bn = SE_BLOCK_TABLE[TableNum].BoxNum >> 8;    // our name

    CloseSndBLOCK(bn);
}

/*
================
FindBoxNumberOfCode

The box that plays a sound, or -1. The sounds that were asked for last in each box count.
================
*/
static int FindBoxNumberOfCode(int Code)
{
    int tn = Code2TableNum(Code);    // our name
    int rn = Code2ReqestNum(Code);
    int bb = SE_BLOCK_TABLE[tn].BoxNum;
    int max = SE_BLOCK_TABLE[tn].MaxChan;
    int bn = SE_BLOCK_TABLE[tn].BoxNum >> 8;
    int ii;

    for (ii = 0; ii < max; ii++) {
        if (SndINFO.ReqBuff[bn][ii] == rn) {
            return bb + ii;
        }
    }
    return -1;
}

/*
================
PauseSndSE

Lets a sound effect pause
================
*/
void PauseSndSE(int Code)
{
    PauseSoundBoxMIDI(FindBoxNumberOfCode(Code));
}

/*
================
StopSndSE

Stops a sound effect. Nothing in the game calls it.
================
*/
void StopSndSE(int Code)
{
    StopSoundBoxMIDI(FindBoxNumberOfCode(Code));
}

/*
================
StartSndSE

Goes on with a sound effect after a pause
================
*/
void StartSndSE(int Code)
{
    StartSoundBoxMIDI(FindBoxNumberOfCode(Code));
}

/*
================
PlaySndSE

Plays a sound effect in the channel that its code names, or in the next one of its block
================
*/
void PlaySndSE(int Code)
{
    int tn = Code2TableNum(Code);
    int rn = Code2ReqestNum(Code);
    int vol = Code2Volume(Code);    // our name
    int bb = SE_BLOCK_TABLE[tn].BoxNum;
    int bn = SE_BLOCK_TABLE[tn].BoxNum >> 8;
    int co;
    float vv = vol * SndINFO.SeBaseVolume / 4096;

    if (Code & 0x4000) {
        co = Code2Channel(Code);
    } else {
        int max = SE_BLOCK_TABLE[tn].MaxChan;

        co = SndINFO.ReqPointer[bn] % max;
        SndINFO.ReqPointer[bn]++;
    }
    printf("Play SE[%x]", (int) vv);
    SndINFO.ReqBuff[bn][co] = rn;
    PlaySoundBoxMIDI(bb + co, rn, (int) vv);
    printf("..ok\n");
}

/*
================
OpenPlaySndSE

Loads the block of a sound effect and plays it. Nothing in the game calls it.
================
*/
void OpenPlaySndSE(int Code)
{
    OpenSndSE(Code2TableNum(Code));
    PlaySndSE(Code);
}

/*
================
IsPlayendSndSE

Has the sound effect ended?. Nothing in the game calls it.
================
*/
int IsPlayendSndSE(int Code)
{
    return IsPlayEndOfSoundBoxMIDI(FindBoxNumberOfCode(Code));
}

/*
================
OpenSndVOICE

Loads a block of voices
================
*/
void OpenSndVOICE(int TableNum)
{
    OpenVoiceBLOCK(TableNum);
}

/*
================
OpenWaitSndVOICE

Loads a block of voices and waits for it
================
*/
void OpenWaitSndVOICE(int TableNum)
{
    OpenSndVOICE(TableNum);
    WaitCompleteOfSoundBox();
}

/*
================
CloseSndVOICE

Closes a block of voices
================
*/
void CloseSndVOICE(int TableNum)
{
    CloseSndSE(TableNum);
}

/*
================
PauseSndVOICE

Lets a voice pause
================
*/
void PauseSndVOICE(int Code)
{
    PauseSndSE(Code);
}

/*
================
StartSndVOICE

Goes on with a voice after a pause
================
*/
void StartSndVOICE(int Code)
{
    StartSndSE(Code);
}

/*
================
PlaySndVOICE

Plays a voice in the channel that its code names, or in the next one of its block
================
*/
void PlaySndVOICE(int Code)
{
    int tn = Code2TableNum(Code);
    int rn = Code2ReqestNum(Code);
    int vol = Code2Volume(Code);    // our name
    int bb = SE_BLOCK_TABLE[tn].BoxNum;
    int bn = SE_BLOCK_TABLE[tn].BoxNum >> 8;
    int pn;
    int cc;
    float vv = vol * SndINFO.SeBaseVolume / 4096;

    if (Code & 0x4000) {
        pn = Code2Channel(Code);
    } else {
        int max = SE_BLOCK_TABLE[tn].MaxChan;

        pn = SndINFO.ReqPointer[bn] % max;
        SndINFO.ReqPointer[bn]++;
    }
    cc = SE_BLOCK_TABLE[tn].ChanNum + pn * 2;
    SndINFO.ReqBuff[bn][pn] = rn;
    printf("Play VOICE[%x]", (int) vv);
    PlaySoundBoxVOICE(bb + pn, rn, cc, (int) vv, 0);
    printf("..ok\n");
}

/*
================
PlaySndVOICE_VOL_PIT

PlaySndVOICE() with a volume and a pitch of its own
================
*/
void PlaySndVOICE_VOL_PIT(int Code, int Volume, int Pitch)
{
    float vv = Volume * SndINFO.SeBaseVolume / 4096;
    int tn = Code2TableNum(Code);
    int rn = Code2ReqestNum(Code);
    int bb = SE_BLOCK_TABLE[tn].BoxNum;
    int bn = SE_BLOCK_TABLE[tn].BoxNum >> 8;
    int co;
    int cc;    // our name

    if (Code & 0x4000) {
        co = Code2Channel(Code);
    } else {
        int max = SE_BLOCK_TABLE[tn].MaxChan;

        co = SndINFO.ReqPointer[bn] % max;
        SndINFO.ReqPointer[bn]++;
    }
    printf("Play VOICE2");
    cc = SE_BLOCK_TABLE[tn].ChanNum + co * 2;
    SndINFO.ReqBuff[bn][co] = rn;
    PlaySoundBoxVOICE(bb + co, rn, cc, (int) vv, Pitch);
    printf("..ok\n");
}

/*
================
OpenPlaySndVOICE

Loads the block of a voice and plays it. Nothing in the game calls it.
================
*/
void OpenPlaySndVOICE(int Code)
{
    OpenSndVOICE(Code2TableNum(Code));
    PlaySndVOICE(Code);
}

/*
================
IsPlayendSndVOICE

Has the voice ended?. Nothing in the game calls it.
================
*/
int IsPlayendSndVOICE(int Code)
{
    return IsPlayEndOfSoundBoxVOICE(FindBoxNumberOfCode(Code));
}

/*
================
OpenSndStream

Prepares music as a stream. The other music ends.
================
*/
void OpenSndStream(int Code)
{
    int rn = Code2ReqestNum(Code);    // our name
    int vol = Code2Volume(Code);      // our name
    int fn = STR_BLOCK_TABLE[rn];

    SndINFO.StreamVolume = vol;
    CloseSndBGM();
    OpenSoundBoxStream(0x2100, fn);
    SndINFO.StreamFileNum = fn;
}

/*
================
OpenWaitSndStream

Prepares a stream and waits for it
================
*/
void OpenWaitSndStream(int Code)
{
    OpenSndStream(Code);
    WaitCompleteOfSoundBox();
}

/*
================
CloseSndStream

Closes the stream
================
*/
void CloseSndStream(void)
{
    printf("Close Stream[%d]\n", SndINFO.StreamFileNum);
    CloseSoundBoxStream(0x2100);
    SndINFO.StreamFileNum = -1;
}

/*
================
PlaySndStream

Plays the stream that is prepared
================
*/
void PlaySndStream(void)
{
    float vol = SndINFO.StreamVolume * SndINFO.BgmBaseVolume / 4096;

    printf("Play Stream[%x]", (int) vol);
    PlaySoundBoxStream(0x2100, 0x204, (int) vol);
    printf("..ok\n");
}

/*
================
PauseSndStream

Lets the stream pause
================
*/
void PauseSndStream(void)
{
    PauseSoundBoxStream(0x2100);
}

/*
================
StopSndStream

Stops the stream. Nothing in the game calls it.
================
*/
void StopSndStream(void)
{
    StopSoundBoxStream(0x2100);
}

/*
================
StartSndStream

Goes on with the stream after a pause
================
*/
void StartSndStream(void)
{
    StartSoundBoxStream(0x2100);
}

/*
================
OpenPlaySndStream

Prepares a stream and plays it
================
*/
void OpenPlaySndStream(int Code)
{
    OpenSndStream(Code);
    PlaySndStream();
}

/*
================
OpenPlayWaitSndStream

Prepares a stream, waits for it and plays it
================
*/
void OpenPlayWaitSndStream(int Code)
{
    OpenWaitSndStream(Code);
    PlaySndStream();
}

/*
================
IsPlayendSndStream

Has the stream ended?
================
*/
int IsPlayendSndStream(void)
{
    return IsPlayEndOfSoundBoxStream(0x2100);
}

/*
================
CloseAllSnd

Closes all sounds but the system ones, and waits for that
================
*/
void CloseAllSnd(void)
{
    CloseAllSndBLOCK();
    CloseSndStream();
    CloseSndBGM();
    WaitCompleteOfSoundBox();

    printf("All Close Complete\n");
}

/*
================
SetMasterVolume

Sets the volume of all sounds, 0x3FFF at the most
================
*/
void SetMasterVolume(short Volume)
{
    if (Volume > 0x3FFF) {
        Volume = 0x3FFF;
    }
    SetSoundMasterVolume(Volume, Volume);
}

/*
================
SetBaseBgmVolume

Sets the volume of the music, 4096 for the full one
================
*/
void SetBaseBgmVolume(short Volume)
{
    printf("Bgm Volume[%x]", Volume);
    SndINFO.BgmBaseVolume = Volume;
    SetSoundBoxVolumeMIDI(0x2000, SndINFO.BgmVolume * Volume / 4096);
    printf("..ok\n");
}

/*
================
SetBaseSeVolume

Sets the volume of effects and voices, 4096 for the full one
================
*/
void SetBaseSeVolume(short Volume)
{
    printf("SE Volume[%x]", Volume);
    SndINFO.SeBaseVolume = Volume;
    printf("..ok\n");
}

/*
================
ResetSoundVolume

Sets the volumes that the player has chosen
================
*/
void ResetSoundVolume(void)
{
    SetMasterVolume(tTitleSaveGame.config.Master_Volume * 16383 / 20);
    SetBaseBgmVolume(tTitleSaveGame.config.Music_Volume * 4096 / 20);
    SetBaseSeVolume(tTitleSaveGame.config.SE_Volume * 4096 / 20);
}

/*
================
SetMovieSndVolume

Sets the volume for a film from what the player has chosen. Nothing in the game calls it.
================
*/
void SetMovieSndVolume(void)
{
    // BUG: integer division before conversion to float gives 0 unless both volumes are 20
    float vol = tTitleSaveGame.config.Master_Volume * tTitleSaveGame.config.Music_Volume / 400;

    SetMasterVolume(vol * 16383.0f);
}

/*
================
SetStereoMixing

Writes down whether the sound is to be stereo
================
*/
void SetStereoMixing(int IsSTEREO)
{
    SndINFO.IsSTEREO = IsSTEREO;
}

/*
================
OpenSndSystem

Starts the sound system at the first call, and loads the system sounds
================
*/
void OpenSndSystem(void)
{
    int ii;

    if (SndINFO.IsSystemOpen) {
        return;
    }

    for (ii = 0; ii < 16; ii++) {
        SndINFO.BlockTableNum[ii] = -1;
    }
    SndINFO.IsSystemOpen = 1;
    SndINFO.StreamFileNum = -1;
    SndINFO.BgmFileNum = -1;

    OpenSoundBoxSystem();
    OpenWaitSndVOICE(VOICE_BLOCK_SYSTEM);
}

/*
================
OpenGameSePackage

Loads all sounds of a game, and waits for them
================
*/
void OpenGameSePackage(void)
{
    CloseAllSnd();

    OpenSndVOICE(VOICE_BLOCK_CAR);
    OpenSndVOICE(VOICE_BLOCK_EVENT);
    OpenSndVOICE(VOICE_BLOCK_HOLL);
    OpenSndVOICE(VOICE_BLOCK_KANSEI);
    SndINFO.IsStartGameMc = 1;
    WaitCompleteOfSoundBox();
}

/*
================
OpenGameSePachage

The same as OpenGameSePackage(), under its misspelled name
================
*/
void OpenGameSePachage(void)
{
    OpenGameSePackage();
}

/*
================
PlayGameMC

Loads what the announcer (MC) says, and plays it
================
*/
void PlayGameMC(int McCode)
{
    printf("Play GameMC\n");
    SndINFO.IsStartGameMc = 0;
    OpenSndVOICE(Code2TableNum(McCode));
    PlaySndVOICE(McCode);
    printf("MC..ok\n");
}

/*
================
OpenGameMC

Loads what the announcer says. Nothing in the game calls it.
================
*/
void OpenGameMC(int McCode)
{
    OpenSndVOICE(Code2TableNum(McCode));
}

/*
================
CloseGameMC

Closes what the announcer says
================
*/
static void CloseGameMC(void)
{
    CloseSndVOICE(Code2TableNum(0x43F00));
}

/*
================
IsReadendGameMC

Has all been loaded?. Nothing in the game calls it.
================
*/
int IsReadendGameMC(void)
{
    return GetCommandCountOfSoundBox() == 0;
}

/*
================
IsPlayendGameMC

Has the announcer ended? Yes, too, when nothing was played since the sounds of the game were loaded or the music began.
================
*/
int IsPlayendGameMC(void)
{
    if (GetCommandCountOfSoundBox() > 0) {
        return 0;
    } else if (SndINFO.IsStartGameMc) {
        return 1;
    } else {
        int tn = Code2TableNum(0x43F00);       // our name

        return IsPlayEndOfSoundBoxVOICE(SE_BLOCK_TABLE[tn].BoxNum);
    }
}

/*
================
PlayGameStream

Plays music as a stream. The announcer ends.
================
*/
void PlayGameStream(int StreamCode)
{
    printf("Play GAME Stream\n");
    CloseGameMC();
    OpenPlaySndStream(StreamCode);
    printf("stream..ok\n");
    SndINFO.IsStartGameMc = 1;
}

#include "1sndnum.inc"

/*
================
StartGameSndPause

Lets the music and the sound of the hall pause
================
*/
void StartGameSndPause(void)
{
    PauseSndStream();
    PauseSndVOICE(0x23F00);
}

/*
================
ExitGameSndPause

Goes on with the music and the sound of the hall
================
*/
void ExitGameSndPause(void)
{
    StartSndStream();
    StartSndVOICE(0x23F00);
}

/*
================
OpenSndKanseiManager

Allows all cheers again
================
*/
static void OpenSndKanseiManager(void)
{
    SndINFO.KanseiTimer = 0;
    SndINFO.KanseiNreq = 0;
}

/*
================
CloseSndKanseiManager

Empty
================
*/
static void CloseSndKanseiManager(void)
{
}

/*
================
ExSndKanseiManager

Allows one more cheer every 42 frames
================
*/
static void ExSndKanseiManager(void)
{
    if (SndINFO.KanseiNreq > 0) {
        if (SndINFO.KanseiTimer > 40) {
            SndINFO.KanseiNreq--;
            SndINFO.KanseiTimer = 0;
        } else {
            SndINFO.KanseiTimer++;
        }
    }
}

/*
================
RequestSndKansei

Plays a cheer of the crowd, unless there were 3 of them just now or 11 commands are waiting already
================
*/
void RequestSndKansei(int Code)
{
    if (SndINFO.Ncommand >= 11) {
        return;
    }
    if (SndINFO.KanseiNreq >= 3) {
        return;
    }
    SndINFO.KanseiNreq++;
    SndINFO.Ncommand++;
    PlaySndVOICE(Code);

    return;
}

/*
================
OpenSndCarSeManager

Allows all car sounds again
================
*/
static void OpenSndCarSeManager(void)
{
    SndINFO.CarSeTimer = 0;
    SndINFO.CarSeNreq = 0;
}

/*
================
CloseSndCarSeManager

Empty
================
*/
static void CloseSndCarSeManager(void)
{
}

/*
================
ExSndCarSeManager

Allows one more car sound every 8 frames
================
*/
static void ExSndCarSeManager(void)
{
    if (SndINFO.CarSeNreq > 0) {
        if (SndINFO.CarSeTimer > 6) {
            SndINFO.CarSeNreq--;
            SndINFO.CarSeTimer = 0;
        } else {
            SndINFO.CarSeTimer++;
        }
    }
}

/*
================
RequestSndCarSe

Plays a sound of a car, unless there were 8 of them just now or 14 commands are waiting already
================
*/
void RequestSndCarSe(int Code)
{
    if (SndINFO.Ncommand >= 14) {
        return;
    }
    if (SndINFO.CarSeNreq >= 8) {
        return;
    }
    SndINFO.CarSeNreq++;
    SndINFO.Ncommand++;
    PlaySndVOICE(Code);

    return;
}

/*
================
RequestSndCarSe2

RequestSndCarSe() with a volume and a pitch of its own
================
*/
void RequestSndCarSe2(int Code, int Volume, int Pitch)
{
    if (SndINFO.Ncommand >= 14) {
        return;
    }
    if (SndINFO.CarSeNreq >= 8) {
        return;
    }
    SndINFO.CarSeNreq++;
    SndINFO.Ncommand++;
    PlaySndVOICE_VOL_PIT(Code, Volume, Pitch);

    return;
}

/*
================
OpenGameSndManager

Allows all cheers and car sounds again
================
*/
void OpenGameSndManager(void)
{
    OpenSndKanseiManager();
    OpenSndCarSeManager();
}

/*
================
CloseGameSndManager

Does nothing
================
*/
void CloseGameSndManager(void)
{
    CloseSndKanseiManager();
    CloseSndCarSeManager();
}

/*
================
ExGameSndManager

To be called in every frame: counts the commands that the sound system still has to do, and lets new cheers and car sounds pass
================
*/
void ExGameSndManager(void)
{
    SndINFO.Ncommand = GetCommandCountOfSoundBox();
    ExSndKanseiManager();
    ExSndCarSeManager();
}
