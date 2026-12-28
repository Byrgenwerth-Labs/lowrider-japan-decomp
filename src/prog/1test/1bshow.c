// 1bshow.c -- the films of the body show, one after another. Nothing in the game leads here.

#include "common.h"

static void ExPadCheck(void);

/*
================
ExPadCheck

While a film runs: circle stops it and lets it go on, triangle ends it
================
*/
static void ExPadCheck(void)
{
    Pad_read();
    Event();
    if (trg1 & SCE_PADRright) {
        RequestPauseOfMovie();
    }
    if (trg1 & SCE_PADRup) {
        RequestExitOfMovie();
    }
}

/*
================
BodyShow

Shows the fourth film of the body show. Nothing in the game calls it.
================
*/
void BodyShow(void)
{
    static int tbl[7] = { kFN_BSHOW1_PSS, kFN_BSHOW2_PSS, kFN_BSHOW3_PSS, kFN_BSHOW4_PSS, kFN_BSHOW5_PSS, kFN_OPENING_PSS, kFN_ENDING1_PSS };

    FileNumberToMovie(ExPadCheck, tbl[3]);
    tOrder.main_mode += 2;
}
