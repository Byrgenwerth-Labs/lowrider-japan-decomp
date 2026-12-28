// 3paintld.c -- the screen that loads the picture of the mural from the memory card

#include "common.h"

static void ExDrawPaint(void);
static void ExMessage(void);
static int ExYesNo(void);
static void SetYesOfExYesNo(void);
static void SetNoOfExYesNo(void);
static void InitYesNo(void);
static int SelectYesNo(void);
static int IsExit(void);
static int IsKakunin(void);
static void SetLoadData(void);
static void PHASE_START(void);
static void PHASE_LOAD_ENTRY(void);
static void PHASE_LOAD_WAIT(void);
static void PHASE_EXIST_WAIT(void);
static void PHASE_RETRY_CHECK(void);
static void PHASE_EXIT(void);
static void PHASE_COMPLETE_WAIT(void);
static void PHASE_WARNING(void);
static void PHASE_KAKUNIN(void);
static void ExModeJump(void);
static void OpenManager(void);
static void CloseManager(void);
static void ExManager(void);
static void OpenMusic(void);
static void CloseMusic(void);
static void quit_job(void);
static void ExExitManager(void);

enum {
    PN_START = 0,
    PN_LOAD_ENTRY = 1,
    PN_LOAD_WAIT = 2,
    PN_RETRY_CHECK = 3,
    PN_COMPLETE_WAIT = 4,
    PN_WARNING = 5,
    PN_KAKUNIN = 6,
    PN_EXIST_WAIT = 7,
    PN_EXIT = 8
};

static StINFO Info;
static int yes_no;

/*
================
ExDrawPaint

Would draw the picture; does nothing
================
*/
static void ExDrawPaint(void)
{
}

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
SetYesOfExYesNo

Puts the question on yes. Nothing calls it.
================
*/
static void SetYesOfExYesNo(void)
{
    yes_no = 0;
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
IsExit

Whether the player wants to go back: triangle or square
================
*/
static int IsExit(void)
{
    if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        PlaySndVOICE(0x3F02);
        return 1;
    }
    return 0;
}

/*
================
IsKakunin

Whether the player agrees: circle or cross
================
*/
static int IsKakunin(void)
{
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        PlaySndVOICE(0x3F00);
        return 1;
    }
    return 0;
}

/*
================
SetLoadData

Puts the loaded picture on the mural
================
*/
static void SetLoadData(void)
{
    McCopyPaintDataToGamePaint(Info.PaintBuffer);
}

/*
================
PHASE_START

The beginning. Warns against taking the memory card out.
================
*/
static void PHASE_START(void)
{
    SetMcMessageNumber(McMN_WARNING);
    Info.IsDrawPaint = 0;
    Info.IsNOTEXIST = 0;
    Info.PhaseNum++;
}

/*
================
PHASE_LOAD_ENTRY

Begins to load the picture
================
*/
static void PHASE_LOAD_ENTRY(void)
{
    EntryMcLoad(0, 0, ACCESS_PAINT, Info.PaintBuffer, 0, 0, IsExit, IsKakunin);
    Info.PhaseNum++;
}

/*
================
PHASE_LOAD_WAIT

Waits for it. Then the player is asked whether to take it, or told that there is none. With an error he is asked whether to try again.
================
*/
static void PHASE_LOAD_WAIT(void)
{
    int ret = ExMcLoad();

    if (ret != 0) {
        InitYesNo();
        if (ret > 0) {
            if (Info.PaintBuffer->IsUse) {
                Info.IsDrawPaint = 1;
                Info.PhaseNum = PN_KAKUNIN;
            } else {
                SetMcMessageNumber(McMN_NOTEXIST_PAINTDATA);
                Info.PhaseNum = PN_WARNING;
            }
        } else {
            if (GetMcLoadResult() == -3) {    // there is no card
                Info.IsNOTEXIST = 1;
            }
            Info.PhaseNum = PN_RETRY_CHECK;
        }
    }
}

/*
================
PHASE_EXIST_WAIT

Waits for a memory card. When the player presses a button he is asked whether to try again.
================
*/
static void PHASE_EXIST_WAIT(void)
{
    SetMcMessageNumber(McMN_NOTEXIST);
    Info.IsDrawPaint = 0;
    Info.IsNOTEXIST = 1;
    if (IsMcardExist()) {
        Info.PhaseNum = PN_START;
    } else if (IsKakunin()) {
        SetNoOfExYesNo();
        Info.PhaseNum = PN_RETRY_CHECK;
    } else if (IsExit()) {
        Info.PhaseNum = PN_RETRY_CHECK;
    }
}

/*
================
PHASE_RETRY_CHECK

Asks whether to try again. A card that was missing and is put in is the same as yes.
================
*/
static void PHASE_RETRY_CHECK(void)
{
    int ee = IsMcardExist();

    SetMcMessageNumber(McMN_RETRY_LOAD);
    if (Info.IsNOTEXIST && ee) {
        Info.PhaseNum = PN_START;
    } else if (!Info.IsNOTEXIST && !ee) {
        Info.PhaseNum = PN_EXIST_WAIT;
    } else {
        switch (SelectYesNo()) {
        case 1:
            Info.PhaseNum = PN_START;
            break;
        case 2:
            Info.PhaseNum = PN_EXIT;
            break;
        }
    }
}

/*
================
PHASE_EXIT

Fades out and goes back to the painting of the mural
================
*/
static void PHASE_EXIT(void)
{
    if (!tSysFade.IsBlackFading) {
        setPaintLoadEndToReturn();
        cmn_fadeOut_submode(tOrder.sub_mode + 1, tTitleSaveGame.game_after_return);
        Info.PhaseNum++;
    }
}

/*
================
PHASE_COMPLETE_WAIT

Says that all is loaded, until the player presses a button
================
*/
static void PHASE_COMPLETE_WAIT(void)
{
    SetMcMessageNumber(McMN_LOAD_COMPLETE);
    if (IsKakunin() || IsExit()) {
        Info.PhaseNum = PN_EXIT;
    }
}

/*
================
PHASE_WARNING

Says that there is no picture on the card, until the player presses a button
================
*/
static void PHASE_WARNING(void)
{
    if (!IsMcardExist()) {
        Info.PhaseNum = PN_EXIST_WAIT;
    } else if (IsExit()) {
        Info.PhaseNum = PN_RETRY_CHECK;
    } else if (IsKakunin()) {
        Info.PhaseNum = PN_RETRY_CHECK;
    }
}

/*
================
PHASE_KAKUNIN

Asks whether to take the loaded picture
================
*/
static void PHASE_KAKUNIN(void)
{
    SetMcMessageNumber(McMN_YOMIKOMI_KAKUNIN);
    if (!IsMcardExist()) {
        Info.PhaseNum = PN_EXIST_WAIT;
    } else if (IsExit()) {
        Info.PhaseNum = PN_RETRY_CHECK;
    } else {
        switch (SelectYesNo()) {
        case 1:
            SetLoadData();
            Info.PhaseNum = PN_COMPLETE_WAIT;
            break;
        case 2:
            Info.PhaseNum = PN_RETRY_CHECK;
            break;
        }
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
    static void *TBL[10] = {
        PHASE_START,
        PHASE_LOAD_ENTRY,
        PHASE_LOAD_WAIT,
        PHASE_RETRY_CHECK,
        PHASE_COMPLETE_WAIT,
        PHASE_WARNING,
        PHASE_KAKUNIN,
        PHASE_EXIST_WAIT,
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

Goes to the first phase and gets memory for the picture
================
*/
static void OpenManager(void)
{
    Info.PhaseNum = PN_START;
    Info.IsDrawPaint = 0;
    Info.PaintBuffer = _QmallocDEB(sizeof(StMcPaintData), "1test/3paintld.c", 451);
}

/*
================
CloseManager

Frees that memory
================
*/
static void CloseManager(void)
{
    QfreeX(Info.PaintBuffer);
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
    ExDrawPaint();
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
PaintLoadMode

The screen that loads the picture of the mural from the memory card, until the main mode changes
================
*/
void PaintLoadMode(void)
{
    int mode = tOrder.main_mode;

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
        GC_makeMatrix(pDefaultGC);
        Event();
        GC_frameEnd(pDefaultGC);
    }

    CloseMusic();
    CloseManager();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    McDisp_destroy();
}
