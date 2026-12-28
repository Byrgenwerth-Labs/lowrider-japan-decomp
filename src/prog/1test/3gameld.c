// 3gameld.c -- the screen that loads a saved game from the memory card

#define StINFO SharedStINFO    // types.h has the other files' StINFO
#include "common.h"
#undef StINFO

static void ExDrawBlock(void);
static void ExMessage(void);
static int ExYesNo(void);
static void SetYesOfExYesNo(void);
static void SetNoOfExYesNo(void);
static void InitYesNo(void);
static int SelectYesNo(void);
static int IsExit(void);
static int IsKakunin(void);
static int ExBlockSelect(void);
static void SetLoadData(void);
static void PHASE_START(void);
static void PHASE_LOAD_ENTRY(void);
static void PHASE_LOAD_WAIT(void);
static void PHASE_SELECT(void);
static void PHASE_COMPLETE_WAIT(void);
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
    PN_SELECT = 3,
    PN_COMPLETE_WAIT = 4,
    PN_RETRY_CHECK = 5,
    PN_EXIST_WAIT = 6,
    PN_EXIT = 7
};

typedef struct {
    int PhaseNum;                                   // 0x0
    int Timer;                                      // 0x4
    int BlockNum;                                   // 0x8
    int IsDrawBlock;                                // 0xC
    int IsNOTEXIST;                                 // 0x10
    StMcSystemData *GameBuff;                       // 0x14
} StINFO;    // 0x18 bytes

static StINFO Info;
static int yes_no;

/*
================
ExDrawBlock

Draws the chosen one of the four saved games, once they are loaded
================
*/
static void ExDrawBlock(void)
{
    if (Info.IsDrawBlock) {
        DispGameBlock(Info.GameBuff, Info.BlockNum);
    }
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
ExBlockSelect

Goes through the four saved games with the arrows. Returns 1 when the player takes the chosen one.
================
*/
static int ExBlockSelect(void)
{
    if (trg1 & (SCE_PADLup | SCE_PADLright)) {
        PlaySndVOICE(0x3F01);
        Info.BlockNum++;
        if (Info.BlockNum >= 4) {
            Info.BlockNum = 0;
        }
    } else if (trg1 & (SCE_PADLdown | SCE_PADLleft)) {
        PlaySndVOICE(0x3F01);
        Info.BlockNum--;
        if (Info.BlockNum < 0) {
            Info.BlockNum = 3;
        }
    }
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        return 1;
    }
    return 0;
}

/*
================
SetLoadData

Goes on with the chosen game, its volumes as well
================
*/
static void SetLoadData(void)
{
    McCopyBlockDataToGameData(&Info.GameBuff->BLOCK[Info.BlockNum]);
    ResetSoundVolume();
    setFileLoadEndToReturn(1);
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
    Info.IsDrawBlock = 0;
    Info.IsNOTEXIST = 0;
    Info.PhaseNum++;
}

/*
================
PHASE_LOAD_ENTRY

Begins to load the four saved games
================
*/
static void PHASE_LOAD_ENTRY(void)
{
    EntryMcLoad(0, 0, ACCESS_HEAD_ALL_BLOCK, Info.GameBuff, 0, 0, IsExit, IsKakunin);
    Info.PhaseNum++;
}

/*
================
PHASE_LOAD_WAIT

Waits for them. With an error the player is asked whether to try again.
================
*/
static void PHASE_LOAD_WAIT(void)
{
    int ret = ExMcLoad();

    if (ret != 0) {
        InitYesNo();
        if (ret > 0) {
            Info.BlockNum = Info.GameBuff->HEADER.LastAccessBlock;
            Info.PhaseNum = PN_SELECT;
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
PHASE_SELECT

The player chooses a game. An empty place only gives a sound.
================
*/
static void PHASE_SELECT(void)
{
    SetMcMessageNumber(McMN_SELECT);
    Info.IsDrawBlock = 1;
    if (!IsMcardExist()) {
        Info.PhaseNum = PN_EXIST_WAIT;
    } else if (IsExit()) {
        Info.PhaseNum = PN_RETRY_CHECK;
    } else if (ExBlockSelect()) {
        if (Info.GameBuff->BLOCK[Info.BlockNum].IsUse) {
            PlaySndVOICE(0x3F00);
            SetLoadData();
            Info.PhaseNum = PN_COMPLETE_WAIT;
        } else {
            PlaySndVOICE(0x3F06);
        }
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
PHASE_EXIST_WAIT

Waits for a memory card. When the player presses a button he is asked whether to try again.
================
*/
static void PHASE_EXIST_WAIT(void)
{
    SetMcMessageNumber(McMN_NOTEXIST);
    Info.IsDrawBlock = 0;
    Info.IsNOTEXIST = 1;
    SetNoOfExYesNo();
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
PHASE_EXIT

Fades out and goes back to the screen that called this one
================
*/
static void PHASE_EXIT(void)
{
    if (!tSysFade.IsBlackFading) {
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
    static void *TBL[9] = {
        PHASE_START,
        PHASE_LOAD_ENTRY,
        PHASE_LOAD_WAIT,
        PHASE_SELECT,
        PHASE_COMPLETE_WAIT,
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

Goes to the first phase and gets memory for the saved games
================
*/
static void OpenManager(void)
{
    Info.PhaseNum = PN_START;
    Info.IsDrawBlock = 0;
    Info.GameBuff = _QmallocDEB(sizeof(StMcSystemData), "1test/3gameld.c", 451);
}

/*
================
CloseManager

Frees that memory
================
*/
static void CloseManager(void)
{
    QfreeX(Info.GameBuff);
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
    ExDrawBlock();
    ExMessage();
    ExMcard();
}

/*
================
OpenMusic

Plays the music of this screen
================
*/
static void OpenMusic(void)
{
    OpenPlaySndBGM(0x3F01);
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
GameLoadMode

The screen that loads a saved game from the memory card, until the main mode changes
================
*/
void GameLoadMode(void)
{
    int mode = tOrder.main_mode;

    SubModeWorkInit();
    sceGsSyncV(0);
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    McDisp_create();

    setFileLoadEndToReturn(0);
    OpenMusic();
    OpenManager();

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

