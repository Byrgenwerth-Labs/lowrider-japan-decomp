// 4mouse.c -- a mouse for the menus: how far it has moved, and its buttons

#include "common.h"

u_int musTrg1;

/*
================
MouseConditon_init

Empties the state of a mouse
================
*/
void MouseConditon_init(StMouse *ptMouse)
{
    memset(ptMouse, 0, sizeof(StMouse));
}

/*
================
MouseConditon_read

Asks what mouse nb has done since the last frame: mx, my and wheel are its movement, `pad` the buttons that are down
================
*/
void MouseConditon_read(StMouse *ptMouseCon, int nb)
{
    StMouseParam *mouse;
    char now_trg;

    now_trg = 0;
    UsbMouse_read();
    mouse = UsbMouse_getParam(nb);
    ptMouseCon->mx = 0;
    ptMouseCon->my = 0;
    ptMouseCon->wheel = 0;
    ptMouseCon->isConect = UsbMouse_change_device();
    if (ptMouseCon->isConect) {
        ptMouseCon->trx = 0;
        ptMouseCon->trg = 0;
        ptMouseCon->pad = 0;
    } else if (mouse) {
        ptMouseCon->mx = mouse->mx;
        ptMouseCon->my = mouse->my;
        ptMouseCon->wheel = mouse->wheel[0];
        ptMouseCon->pad = mouse->button;
        now_trg = mouse->button;
    }
    // BUG: a button that stays down counts as just pressed in every second frame: its last state was meant, not the last result
    ptMouseCon->trg = now_trg & (now_trg ^ ptMouseCon->trg);
    ptMouseCon->trx = ptMouseCon->pad & (ptMouseCon->pad ^ ptMouseCon->trx);
}
