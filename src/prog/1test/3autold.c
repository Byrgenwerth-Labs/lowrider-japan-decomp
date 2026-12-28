// 3autold.c -- loading the last game and the picture of the mural by itself, at the start of the program

#define StINFO SharedStINFO    // types.h has the other files' StINFO
#include "common.h"
#undef StINFO

static void ExMessage(void);
static int ExYesNo(void);
static void SetNoOfExYesNo(void);
static void InitYesNo(void);
static int SelectYesNo(void);
static int IsKakunin(void);
static void SetLoadData(void);
static void PHASE_LOAD_ENTRY(void);
static void PHASE_LOAD_WAIT(void);
static void PHASE_EXIT(void);
static void ExModeJump(void);
static void OpenManager(void);
static void CloseManager(void);
static void ExManager(void);
static void OpenMusic(void);
static void CloseMusic(void);
static void quit_job(void);
static void ExExitManager(void);

typedef struct {
    int PhaseNum;                                   // 0x0
    StMcSystemData *AutoLoadBuff;                   // 0x4
} StINFO;    // 0x8 bytes

static StINFO Info;
static int yes_no;

/*
================
ExMessage

Draws the message that is set, if there is one
================
*/
static void ExMessage(void)
{
    int nn = GetMcMessageNumber();

    if (nn > 0) {
        McDisp_put(64, 2, nn);
    }
}

/*
================
ExYesNo

Draws the question "yes or no" and asks the pad: an arrow goes to the other answer, circle or cross takes it, triangle or square means no.
Returns 1 for yes, 2 for no, and 0 as long as the player thinks.
================
*/
static int ExYesNo(void)
{
    if (trg1 & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft)) {
        yes_no ^= 1;
        PlaySndVOICE(0x3F01);
    }
    McDisp_yesno(0, 90, 64, 2, (yes_no ^ 1) & 1);
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        if (yes_no) {
            return 2;
        }
        return 1;
    } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        PlaySndVOICE(0x3F02);
        return 2;
    }
    return 0;
}

/*
================
SetNoOfExYesNo

Puts the question on no
================
*/
static void SetNoOfExYesNo(void)
{
    yes_no = 1;
}

/*
================
InitYesNo

Begins a question, with no as the answer that is offered
================
*/
static void InitYesNo(void)
{
    SetNoOfExYesNo();
}

/*
================
SelectYesNo

Asks the question. Returns 1 for yes, 2 for no, and 0 as long as the player thinks.
================
*/
static int SelectYesNo(void)
{
    return ExYesNo();
}

/*
================
IsKakunin

Whether the player has read a message: any of the four buttons on the right
================
*/
static int IsKakunin(void)
{
    if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        PlaySndVOICE(0x3F02);
        return 1;
    } else if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        return 1;
    }
    return 0;
}

/*
================
SetLoadData

Goes on with the game in the place that was used last, if there is one, and puts the saved picture on the mural
================
*/
static void SetLoadData(void)
{
    int nn = Info.AutoLoadBuff->HEADER.LastAccessBlock;
    StMcBlockData *block = &Info.AutoLoadBuff->BLOCK[nn];

    if (block->IsUse) {
        McCopyBlockDataToGameData(block);
        setAutoLoadEndToReturn(1);
    }
    McCopyPaintDataToGamePaint(&Info.AutoLoadBuff->PAINT[0]);
}

/*
================
PHASE_LOAD_ENTRY

Begins to load everything
================
*/
static void PHASE_LOAD_ENTRY(void)
{
    EntryMcAutoLoad(0, 0, ACCESS_ALL, Info.AutoLoadBuff, InitYesNo, SelectYesNo, IsKakunin);
    Info.PhaseNum++;
}

/*
================
PHASE_LOAD_WAIT

Waits for it and takes over what was loaded
================
*/
static void PHASE_LOAD_WAIT(void)
{
    int ret = ExMcAutoLoad();

    if (ret != 0) {
        if (ret > 0) {
            SetLoadData();
        }
        Info.PhaseNum++;
    }
}

/*
================
PHASE_EXIT

Fades out and goes on with the next main mode
================
*/
static void PHASE_EXIT(void)
{
    if (!tSysFade.IsBlackFading) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, tOrder.main_mode + 1);
        Info.PhaseNum++;
    }
}

/*
================
ExModeJump

Runs the present phase
================
*/
static void ExModeJump(void)
{
    static void *TBL[4] = {
        PHASE_LOAD_ENTRY,
        PHASE_LOAD_WAIT,
        PHASE_EXIT,
        NULL
    };
    void (*exe)() = TBL[Info.PhaseNum];

    if (exe) {
        (*exe)();
    }
}

/*
================
OpenManager

Goes to the first phase and gets memory for the saved games
================
*/
static void OpenManager(void)
{
    Info.PhaseNum = 0;
    Info.AutoLoadBuff = _QmallocDEB(sizeof(StMcSystemData), "1test/3autold.c", 265);
}

/*
================
CloseManager

Frees that memory
================
*/
static void CloseManager(void)
{
    QfreeX(Info.AutoLoadBuff);
}

/*
================
ExManager

One picture of the screen: its phase, what is drawn, and the memory card
================
*/
static void ExManager(void)
{
    ExModeJump();
    ExMessage();
    ExMcard();
}

/*
================
OpenMusic

Does nothing: this screen has no music
================
*/
static void OpenMusic(void)
{
}

/*
================
CloseMusic

Ends all music and sounds
================
*/
static void CloseMusic(void)
{
    CloseAllSnd();
}

/*
================
quit_job

Between fading in and fading out: nothing
================
*/
static void quit_job(void)
{
}

/*
================
ExExitManager

Fades in at the beginning and out at the end
================
*/
static void ExExitManager(void)
{
    static void (*JUMP_TABLE[4])() = { cmn_fadein_wait, quit_job, cmn_fadeout_wait, cmn_fadeout_wait };

    (*JUMP_TABLE[tOrder.sub_mode])();
}

/*
================
AutoLoadMode

The screen at the start of the program that loads the last game and the picture of the mural by itself, until the main mode changes
================
*/
void AutoLoadMode(void)
{
    int mode = tOrder.main_mode;

    printf("MCARD SIZE = %dKB\n", McGetTotalUseKB());
    setAutoLoadEndToReturn(0);
    SubModeWorkInit();
    sceGsSyncV(0);
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);

    McDisp_create();
    OpenManager();
    OpenMusic();
    Framework_setup(&pDefaultGC->fw);

    while (mode == tOrder.main_mode) {
        CmnSprt_frame_init();
        GC_frameStart(pDefaultGC);
        ExExitManager();
        ExManager();
        Event();
        GC_frameEnd(pDefaultGC);
    }

    CloseMusic();
    CloseManager();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    ResetSoundVolume();
    McDisp_destroy();
}
