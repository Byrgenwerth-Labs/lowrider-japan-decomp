// 1carpad.c -- drives a car with the first pad

#include "common.h"

/*
================
ExCarPad

Reads the pad: square brakes, cross is the accelerator, the cross on the left steers, and each cylinder of the hydraulics has three buttons that raise
it. The left stick, when it is pressed in, puts the car on its wheels again and into the next mode.
================
*/
void ExCarPad(void *Car)
{
    StCARPAD *pad = &((StCAROBJ *) Car)->PAD;

    pad->Digital = pad1;
    pad->Trigger = trg1;
    if (trg1 & 0x0200) {    // the left stick
        int nn = ((StCAROBJ *) Car)->MODE.ModeNum + 1;

        if (nn >= MODE_MAX) {
            nn = MODE_NORMAL;
        }
        ((StCAROBJ *) Car)->MODE.ModeNum = nn;
        CheckResetOutenOfCarobj(Car);
        RequestChangeCarModeNum(Car, nn);
    }

    if (pad1 & SCE_PADRleft) {
        pad->IsDigBRAKE = 1;
    } else {
        pad->IsDigBRAKE = 0;
    }
    pad->IsDigSIDE = 0;
    if (pad1 & SCE_PADRdown) {
        pad->IsDigACCEL = 1;
    } else {
        pad->IsDigACCEL = 0;
    }
    if (pad1 & SCE_PADLright) {
        pad->IsDigRIGHT = 1;
    } else {
        pad->IsDigRIGHT = 0;
    }
    if (pad1 & SCE_PADLleft) {
        pad->IsDigLEFT = 1;
    } else {
        pad->IsDigLEFT = 0;
    }

    if (pad1 & (SCE_PADL2 | SCE_PADRup | SCE_PADRright)) {
        pad->IsDigHYD_FR = 1;
    } else {
        pad->IsDigHYD_FR = 0;
    }
    if (pad1 & (SCE_PADL1 | SCE_PADRup | SCE_PADRleft)) {
        pad->IsDigHYD_FL = 1;
    } else {
        pad->IsDigHYD_FL = 0;
    }
    if (pad1 & (SCE_PADR2 | SCE_PADRright | SCE_PADRdown)) {
        pad->IsDigHYD_RR = 1;
    } else {
        pad->IsDigHYD_RR = 0;
    }
    if (pad1 & (SCE_PADR1 | SCE_PADRdown | SCE_PADRleft)) {
        pad->IsDigHYD_RL = 1;
    } else {
        pad->IsDigHYD_RL = 0;
    }
}

/*
================
InitCarPad
================
*/
void InitCarPad(void *Car)
{
    StCAROBJ *car = (StCAROBJ *) Car;    // our name

    car->PAD.AccelPadType = TYPE_DIGITAL;
    car->PAD.BrakePadType = TYPE_DIGITAL;
    car->PAD.SidePadType = TYPE_DIGITAL;
    car->PAD.Digital = 0;
    car->PAD.Trigger = 0;
}
