// 4ending.c -- the films at the end of the story and of the arcade game

#include "common.h"

/*
================
ending_pad

What goes on during the films. They can't be stopped.
================
*/
void ending_pad(void)
{
    Pad_read();
    Event();
}

/*
================
MD_goldenEnding

The mode kMD_GOLDEN_ENDING: shows the film, then the game is saved, and the program begins with the maker's logo again
================
*/
void MD_goldenEnding(void)
{
    FileNumberToMovie(ending_pad, kFN_ENDING1_PSS);
    setGoldenSaveEndToReturn(kMD_MAKER_LOGO);
    tOrder.main_mode = kMD_FILESAVE;
}

/*
================
MD_arcadeEnding

The mode kMD_ARCADE_ENDING: shows the film, and the program begins with the maker's logo again
================
*/
void MD_arcadeEnding(void)
{
    FileNumberToMovie(ending_pad, kFN_ENDING2_PSS);
    tOrder.main_mode = kMD_MAKER_LOGO;
}
