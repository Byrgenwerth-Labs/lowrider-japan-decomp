// 1sndtest.c -- a test of loading the sounds of a game

#include "common.h"

/*
================
SoundTest

Loads the sounds of a game again and again, and never returns. Nothing in the game calls it.
================
*/
void SoundTest(void)
{
    static int count = 0;

    while (1) {
        printf("\t\t\t\tCOUNT=%d\n", count);
        OpenGameSePackage();
        count++;
    }
}
