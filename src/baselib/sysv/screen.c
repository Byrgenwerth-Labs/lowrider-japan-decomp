// screen.c -- the settings of the screen

#include "common.h"

/*
================
Screen_init

Sets the middle of the screen, the nearest and the farthest distance, and how much narrower a pixel is than high on a screen of disp_w by 224 pixels.
disp_h isn't used.
================
*/
void Screen_init(StScreen *screen, int disp_w, int disp_h)
{
    screen->zmin = 1.0f;
    screen->zmax = 16777215.0f;
    screen->screen_cx = 2048.0f;
    screen->screen_cy = 2048.0f;
    screen->clipZ_near = 1.0f;
    screen->clipZ_far = 65536.0f;
    screen->back_clip_val = 1.0f;
    screen->aspect_x = 1.0f;
    screen->aspect_y = 224.0 * 4.0 / (disp_w * 3.0);
}
