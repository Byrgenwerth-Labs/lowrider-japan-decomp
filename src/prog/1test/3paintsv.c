// 3paintsv.c -- the screen that saves the picture of the mural on the memory card

#include "common.h"

static void ExMessage(void);
static int ExYesNo(void);
static void SetYesOfExYesNo(void);
static void SetNoOfExYesNo(void);
static void InitYesNo(void);
static int SelectYesNo(void);
static int IsExit(void);
static int IsKakunin(void);
static void ResetSaveBuffer(void);
static void PHASE_START(void);
static void PHASE_LOAD_ENTRY(void);
static void PHASE_LOAD_WAIT(void);
static void PHASE_UWAGAKI(void);
static void PHASE_SAVE_ENTRY(void);
static void PHASE_SAVE_WAIT(void);
static void PHASE_RETRY_CHECK(void);
static void PHASE_EXIST_WAIT(void);
static void PHASE_EXIT(void);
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
    PN_UWAGAKI = 3,
    PN_SAVE_ENTRY = 4,
    PN_SAVE_WAIT = 5,
    PN_RETRY_CHECK = 6,
    PN_EXIST_WAIT = 7,
    PN_EXIT = 8
};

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
ResetSaveBuffer

Empties the place of the picture
================
*/
static void ResetSaveBuffer(void)
{
    Info.PaintBuffer->IsUse = 0;
    Info.PaintBuffer->CheckCode = -1;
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
    ResetSaveBuffer();
    Info.IsDrawPaint = 0;
    Info.IsNOTEXIST = 0;
    Info.PhaseNum++;
}

/*
================
PHASE_LOAD_ENTRY

Begins to load the picture that is on the card, to see whether there is one
================
*/
static void PHASE_LOAD_ENTRY(void)
{
    EntryMcLoad(0, 0, ACCESS_PAINT, Info.PaintBuffer, 0, 1, IsExit, IsKakunin);
    Info.PhaseNum++;
}

/*
================
PHASE_LOAD_WAIT

Waits for it. If there is one the player is asked whether to write over it; a card without the files of the game has none. With any other error he
is asked whether to try again.
================
*/
static void PHASE_LOAD_WAIT(void)
{
    int ret = ExMcLoad();

    if (ret != 0) {
        InitYesNo();
        if (ret > 0) {
            if (Info.PaintBuffer->IsUse) {
                Info.PhaseNum = PN_UWAGAKI;
            } else {
                Info.PhaseNum = PN_SAVE_ENTRY;
            }
        } else {
            switch (GetMcLoadResult()) {
            case -1:    // the card isn't formatted
            case -6:    // the files of the game are missing
                Info.PhaseNum = PN_SAVE_ENTRY;
                break;
            case -3:    // there is no card
                Info.IsNOTEXIST = 1;
                Info.PhaseNum = PN_RETRY_CHECK;
                break;
            default:
                Info.PhaseNum = PN_RETRY_CHECK;
                break;
            }
        }
    }
}

/*
================
PHASE_UWAGAKI

Asks whether to write over the picture that is there
================
*/
static void PHASE_UWAGAKI(void)
{
    SetMcMessageNumber(McMN_PAINT_UWAGAKI);
    if (!IsMcardExist()) {
        Info.PhaseNum = PN_EXIST_WAIT;
    } else {
        switch (ExYesNo()) {
        case 2:
            InitYesNo();
            Info.PhaseNum = PN_RETRY_CHECK;
            break;
        case 1:
            Info.PhaseNum = PN_SAVE_ENTRY;
            break;
        }
    }
}

/*
================
PHASE_SAVE_ENTRY

Begins to save the picture of the mural
================
*/
static void PHASE_SAVE_ENTRY(void)
{
    McCopyGamePaintToPaintData(Info.PaintBuffer);
    EntryMcSave(0, 0, ACCESS_PAINT, Info.PaintBuffer, 1, 0, InitYesNo, SelectYesNo, IsExit, IsKakunin);
    Info.PhaseNum++;
}

/*
================
PHASE_SAVE_WAIT

Waits for that. With an error the player is asked whether to try again.
================
*/
static void PHASE_SAVE_WAIT(void)
{
    int ret = ExMcSave();

    if (ret != 0) {
        InitYesNo();
        if (ret > 0) {
            Info.PhaseNum = PN_EXIT;
        } else if (GetMcSaveResult() == -3) {    // there is no card
            Info.PhaseNum = PN_EXIST_WAIT;
        } else {
            Info.PhaseNum = PN_RETRY_CHECK;
        }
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

    SetMcMessageNumber(McMN_RETRY_SAVE);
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
        SetNoOfExYesNo();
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
PHASE_EXIT

Fades out and goes back to the painting of the mural
================
*/
static void PHASE_EXIT(void)
{
    if (!tSysFade.IsBlackFading) {
        setPaintSaveEndToReturn();
        cmn_fadeOut_submode(tOrder.sub_mode + 1, tTitleSaveGame.game_after_return);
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
    static void *TBL[10] = {
        PHASE_START,
        PHASE_LOAD_ENTRY,
        PHASE_LOAD_WAIT,
        PHASE_UWAGAKI,
        PHASE_SAVE_ENTRY,
        PHASE_SAVE_WAIT,
        PHASE_RETRY_CHECK,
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
    Info.PaintBuffer = _QmallocDEB(sizeof(StMcPaintData), "1test/3paintsv.c", 455);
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
PaintSaveMode

The screen that saves the picture of the mural on the memory card, until the main mode changes
================
*/
void PaintSaveMode(void)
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
