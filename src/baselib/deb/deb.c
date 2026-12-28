// deb.c -- settings for debugging

#include "common.h"

static int disp_mode = 3;
static int safe_mode = 0;
static int safe_size = 16;

/*
================
Deb_setDisp

Meant to choose what the debugging display shows. Nothing reads it in this release.
================
*/
void Deb_setDisp(int mode)
{
    disp_mode = mode;
}
