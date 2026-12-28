// 1telop.c -- the lines of text that run over the screen in the street battles: the name of the trick

#include "common.h"

static StTELOP *FindFreeTelop(StTELMAN *man);
static void DisableTelop(StTELOP *Telop);
static void MODE_Nyuujyou(StTELMAN *Man, StTELOP *Telop);
static void MODE_Wait(StTELMAN *Man, StTELOP *Telop);
static void MODE_Taijyou(StTELMAN *Man, StTELOP *Telop);
static void ExTelop(StTELMAN *Man, StTELOP *Telop);
static StTELMAN TelMan;
static StTELMAN *CurrentTelman;

/*
================
FindFreeTelop

Returns a line that isn't in use, or NULL
================
*/
static StTELOP *FindFreeTelop(StTELMAN *man)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        if (!(man->TELOP[ii].Flag & 0x1)) {
            return &man->TELOP[ii];
        }
    }
    return NULL;
}

/*
================
DisableTelop

Takes a line away
================
*/
static void DisableTelop(StTELOP *Telop)
{
    Telop->Flag = 0;
}

/*
================
ClearAllTelop

Takes all lines away
================
*/
void ClearAllTelop(void)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        DisableTelop(&CurrentTelman->TELOP[ii]);
    }
}

/*
================
MODE_Nyuujyou

The line comes in from the right, slower and slower. When it stands, the one before it goes.
================
*/
static void MODE_Nyuujyou(StTELMAN *Man, StTELOP *Telop)
{
    float xx;
    float spd;

    xx = Telop->PosX;
    spd = xx * 0.25f;
    if (spd < 6.0) {
        spd = 6.0f;
    }
    xx -= spd;
    if (xx < 0.0f) {
        xx = 0.0f;
        Telop->Mode++;
        Telop->Timer = 0;
        Man->NowTelop = Telop;
        PlaySndVOICE(0x3F00);
    }
    Telop->PosX = xx;
}

/*
================
MODE_Wait

The line stands for a second, or until the next one has come in
================
*/
static void MODE_Wait(StTELMAN *Man, StTELOP *Telop)
{
    Telop->Timer++;
    if (Man->NowTelop != Telop) {
        Telop->Flag = 0;
    }
    if (Telop->Timer >= 61) {
        Telop->Mode++;
    }
}

/*
================
MODE_Taijyou

The line leaves to the left, faster and faster
================
*/
static void MODE_Taijyou(StTELMAN *Man, StTELOP *Telop)
{
    float xx;
    float spd;

    xx = Telop->PosX;
    spd = xx / 7.0f;
    if (spd > -6.0) {
        spd = -6.0f;
    }
    xx += spd;
    if (xx < -512.0f) {
        Telop->Flag = 0;
    }
    Telop->PosX = xx;
}

/*
================
ExTelop

Moves a line on and draws it
================
*/
static void ExTelop(StTELMAN *Man, StTELOP *Telop)
{
    static void (*TBL[4])() = { MODE_Nyuujyou, MODE_Wait, MODE_Taijyou, NULL };
    void (*exe)();
    float xx;
    float yy;

    exe = TBL[Telop->Mode];
    if (exe) {
        (*exe)(Man, Telop);
    }
    xx = Telop->PosX + Telop->OffX;
    yy = Telop->PosY;
    Fix_putRGBA(xx, yy, Telop->TEXT, 255, 64, 64, 255);
}

/*
================
ExTelopManager

Moves and draws all lines. The street battle calls it in every frame.
================
*/
void ExTelopManager(void)
{
    int ii;

    Fix_selFont(128, 1);
    for (ii = 0; ii < 4; ii++) {
        if (CurrentTelman->TELOP[ii].Flag & 0x1) {
            ExTelop(CurrentTelman, &CurrentTelman->TELOP[ii]);
        }
    }
    Fix_selFont(128, 0);
}

/*
================
EntryTelop

Lets a text run in. KindNum isn't used.
================
*/
void EntryTelop(char *Text, int KindNum)
{
    if (Text) {
        StTELOP *tel;

        tel = FindFreeTelop(CurrentTelman);
        if (tel) {
            int len = strlen(Text);    // our name

            strcpy(tel->TEXT, Text);
            tel->Flag = 1;
            tel->OffX = -(len * 8);
            tel->PosX = 512.0f;
            tel->PosY = -70.0f;
            tel->Mode = 0;
            tel->Timer = 0;
        }
    }
}

/*
================
OpenTelopManager

Begins without lines
================
*/
void OpenTelopManager(void)
{
    int ii;

    CurrentTelman = &TelMan;
    for (ii = 0; ii < 4; ii++) {
        DisableTelop(&CurrentTelman->TELOP[ii]);
    }
}

/*
================
CloseTelopManager

Takes all lines away at the end
================
*/
void CloseTelopManager(void)
{
    ClearAllTelop();
}
