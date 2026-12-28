// 4bdyshow.c -- the film of the body show, which the player sees when he has won an area

#include "common.h"

// for each area
int bdyShowMovie_tbl[] = { kFN_BSHOW1_PSS, kFN_BSHOW1_PSS, kFN_BSHOW2_PSS, kFN_BSHOW3_PSS, kFN_BSHOW4_PSS, kFN_BSHOW5_PSS };

/*
================
bodyShow_pad

What goes on during the film: circle or cross ends it
================
*/
void bodyShow_pad(void)
{
    Pad_read();
    Event();
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        RequestExitOfMovie();
    }
}

/*
================
bodyShow_mode

The mode kMD_BODYSHOW: shows the film of the area, then goes to the map when the whole story has been won, or home
================
*/
void bodyShow_mode(void)
{
    FileNumberToMovie(bodyShow_pad, bdyShowMovie_tbl[tTitleSaveGame.select_area]);
    if (gIsGoldenGamClear == 1) {
        tOrder.main_mode = kMD_AREAMAP;
    } else {
        tOrder.main_mode = kMD_HOME;
    }
}
