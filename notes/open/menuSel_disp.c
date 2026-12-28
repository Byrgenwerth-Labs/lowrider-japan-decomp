// menuSel_disp (prog/menu/4menusel.c, 636 bytes): 0 of 159 instructions differ, but one statement is a guess
//
// OPEN: the original loads IsMenuMode on line 559, a line of its own in front of the loop of line 560, and nothing uses it there. With any statement
// that reads it the function matches as a plain loop; without one 123 of 159 instructions differ, because the compiler then takes the addresses of the
// tables out of the loop. What the statement did with the value can't be seen: `pos = IsMenuMode;`, `ii = IsMenuMode;`, `if (IsMenuMode == 1) { pos = 25; }`
// and `pos = IsMenuMode == 1 ? 25 : 0;` all give the same instructions. A `switch` (10 differ) and a question about tTitleSaveGame.continu as well don't.
/*
================
menuSel_disp

Draws the three words of the menu, the chosen one brighter, and the picture behind them, laid 40 times over itself. "Going on" is missing while no game is in memory
================
*/
void menuSel_disp(void)
{
    int ii;
    int pos;
    StSprite *ptSprit;

    pos = IsMenuMode;    // guess: the original reads IsMenuMode here, but what for can't be seen
    for (ii = 0; ii < 3; ii++) {
        if (IsMenuMode == 1 && tTitleSaveGame.continu == 0 && ii == 1) {
            continue;
        }
        if (ii == menuSel) {
            menuFade[ii] += 3;
            if (menuFade[ii] > 128) {
                menuFade[ii] = 128;
            }
        } else {
            menuFade[ii] -= 3;
            if (menuFade[ii] < 64) {
                menuFade[ii] = 64;
            }
        }
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, 64, 1, 1);
        Sprite_setUV(ptSprit, menuImage[IsMenuMode][ii].xx, menuImage[IsMenuMode][ii].yy,
                menuImage[IsMenuMode][ii].xx + menuImage[IsMenuMode][ii].ww - 1,
                menuImage[IsMenuMode][ii].yy + menuImage[IsMenuMode][ii].hh - 1);
        Sprite_setRGBA(ptSprit, menuFade[ii], menuFade[ii], menuFade[ii], menuFade[ii]);
        if (IsMenuMode == 1 && tTitleSaveGame.continu == 0 && ii == 2) {
            pos = 25;
        } else {
            pos = ii * 25;
        }
        Sprite_setRect(ptSprit, -123, pos, menuImage[IsMenuMode][ii].ww, menuImage[IsMenuMode][ii].hh);
        Sprite_setZ(ptSprit, 300000);
        Sprite_entry(ptSprit);
    }

    for (ii = 0; ii < 40; ii++) {
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, 64, 0, 1);
        Sprite_setUV(ptSprit, 0, 0, 511, 447);
        Sprite_setRect(ptSprit, -256, -96, 512, 448);
        Sprite_setZ(ptSprit, 0);
        Sprite_entry(ptSprit);
    }
}
