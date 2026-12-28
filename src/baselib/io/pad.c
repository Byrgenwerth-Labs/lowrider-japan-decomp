// pad.c -- the pads and other controllers at the two ports: buttons, sticks, pressure and motors

// Where Pad_portOpenAll() stands, the original's file had no prototype for Pad_initPad()
#define Pad_initPad SharedPad_initPad
#include "common.h"
#undef Pad_initPad

static void EvPressSetup3(StEvPress *eve);
static void EvPressSetup1(StEvPress *eve);
static void EvActSetup2(StEvPress *eve);
static void readPadPort(StPort *pPort, int slot);
static void store_dummy(StControler *pCon, unsigned char *buf);
static void store_mouse(StControler *pCon, unsigned char *buf);
static void store_negi(StControler *pCon, unsigned char *buf);
static void store_konami_gun(StControler *pCon, unsigned char *buf);
static void store_degital(StControler *pCon, unsigned char *buf);
static void store_analog(StControler *pCon, unsigned char *buf);
static void store_namco_gun(StControler *pCon, unsigned char *buf);
static void store_dualshock(StControler *pCon, unsigned char *buf);
static void store_TuriCon(StControler *pCon, unsigned char *buf);
static void store_JogCon(StControler *pCon, unsigned char *buf);
static void EvDualShockAnalogSetup1(StEvPress *eve);
static void EvDualShockAnalogSetup2(StEvPress *eve);
static void EvPressSetup2(StEvPress *eve);
static void EvActSetup1(StEvPress *eve);

void (*storeFuncTbl[])() = {
    store_dummy, store_mouse, store_negi, store_konami_gun, store_degital, store_analog, store_namco_gun,
    store_dualshock
};
u_int pad1;
u_int pad2;
u_int trg1;
u_int trg2;
u_int trx1;
u_int trx2;
StPort tPort[2];
static StPadStatus tPadConfig;

static u_char align[6];

/*
================
Pad_setAct

Sets the two motors of a pad, if vibration is in use: act1 switches the small one, act2 is the speed of the large one
================
*/
void Pad_setAct(int port, int slot, int act1, int act2)
{
    if (tPadConfig.bibe) {
        tPort[port].tCon[slot].bibe[0] = act1;
        tPort[port].tCon[slot].bibe[1] = act2;
        scePadSetActDirect(port, slot, tPort[port].tCon[slot].bibe);
    }
}

/*
================
Pad_systemInit

Starts the library of the pads. Everything that can be switched on is off at first.
================
*/
void Pad_systemInit(void)
{
    scePadInit(0);
    tPadConfig.auto_analog = 0;
    tPadConfig.bibe = 0;
    tPadConfig.press = 0;
    tPadConfig.multi = 0;
}

/*
================
Pad_portOpenAll

Opens both ports, each for one pad without a multitap
================
*/
void Pad_portOpenAll(void)
{
    int pp;
    int ss;    // our name

    for (pp = 0; pp < 2; pp++) {
        Pad_initPort(pp);
        for (ss = 0; ss < 1; ss++) {
            tPort[pp].tCon[ss].open = scePadPortOpen(pp, ss, tPort[pp].tCon[ss].ulPadBuf);
            if (tPort[pp].tCon[ss].open) {
                tPort[pp].numDev++;
            }
            Pad_initPad(&tPort[pp].tCon[ss]);
        }
    }
}

/*
================
Pad_portCloseAll

Closes all slots of both ports
================
*/
void Pad_portCloseAll(void)
{
    int pp;
    int ss;

    for (pp = 0; pp < 2; pp++) {
        for (ss = 0; ss < 4; ss++) {
            scePadPortClose(pp, ss);
        }
        Pad_initPort(pp);
    }
}

/*
================
Pad_useAnalogAuto

Sets whether store_degital() puts a pad into analog mode. Without it no button of a pad counts: store_degital() waits for that mode.
================
*/
void Pad_useAnalogAuto(int sw)
{
    tPadConfig.auto_analog = sw;
}

/*
================
Pad_useVibe

Sets whether Pad_setAct() moves the motors
================
*/
void Pad_useVibe(int sw)
{
    tPadConfig.bibe = sw;
}

/*
================
Pad_usePress

Sets whether the pressure of the buttons is read
================
*/
void Pad_usePress(int sw)
{
    tPadConfig.press = sw;
}

/*
================
Pad_useMultiTap

Does nothing in this release
================
*/
void Pad_useMultiTap(int sw)
{
}

/*
================
Pad_initPort

Clears the four slots of a port
================
*/
void Pad_initPort(int port)
{
    int ii;

    tPort[port].numDev = 0;
    tPort[port].is_multi = 0;
    tPort[port].check_multi = 0;
    for (ii = 0; ii < 4; ii++) {
        Pad_initControler(&tPort[port].tCon[ii]);
        tPort[port].tCon[ii].sPort = port;
        tPort[port].tCon[ii].sSlot = ii;
        tPort[port].PortID = port;
    }
}

/*
================
Pad_initPad

Puts everything that is read from a pad to rest: sticks in the middle, no buttons
================
*/
void Pad_initPad(StControler *pCon)
{
    int ii;

    for (ii = 0; ii < 4; ii++) {
        pCon->cAna[ii] = 128;
    }
    for (ii = 0; ii < 12; ii++) {
        pCon->ucPress[ii] = 128;
    }
    for (ii = 0; ii < 4; ii++) {
        pCon->bibe[ii] = 0;
    }
    pCon->sPad = 0;
    pCon->sTrg = 0;
    pCon->sTrgTimer = 0;
    pCon->key_time_max = 30;
    pCon->key_time1 = 30;
}

/*
================
Pad_initControler

Clears a pad, with everything that was found out about its abilities
================
*/
void Pad_initControler(StControler *pCon)
{
    Pad_initPad(pCon);
    pCon->analog_setup = 0;
    pCon->act_check = 0;
    pCon->press_check = 0;
    pCon->IsPressPad = 0;
    pCon->IsPressMode = 0;
}

/*
================
Pad_read

Reads all pads and sets pad1, trg1 and trx1 for the first port and pad2, trg2 and trx2 for the second: the buttons that are down, those just
pressed, and those just pressed or repeated because they stay down.
================
*/
void Pad_read(void)
{
    int pp;
    int ss;
    int ss_max;

    for (pp = 0; pp < 2; pp++) {
        ss_max = tPort[pp].is_multi != 0 ? 4 : 1;
        for (ss = 0; ss < ss_max; ss++) {
            readPadPort(&tPort[pp], ss);
        }
    }
    pad1 = tPort[0].tCon[0].sPad;
    trg1 = tPort[0].tCon[0].sTrg;
    trx1 = tPort[0].tCon[0].sTrgTimer;
    pad2 = tPort[1].tCon[0].sPad;
    trg2 = tPort[1].tCon[0].sTrg;
    trx2 = tPort[1].tCon[0].sTrgTimer;
}

/*
================
readPadPort

Reads one pad, in the way that belongs to its kind
================
*/
static void readPadPort(StPort *pPort, int slot)
{
    int id;
    int state;
    int exid;
    int port;
    unsigned char rdata[32];

    port = pPort->PortID;
    state = scePadGetState(port, slot);
    if (state == scePadStateDiscon) {
        Pad_initPad(&pPort->tCon[slot]);
        pPort->tCon[slot].analog_setup = 0;
        pPort->tCon[slot].press_check = 0;
        pPort->tCon[slot].act_check = 0;
        pPort->tCon[slot].IsPressMode = 0;
        pPort->tCon[slot].sId = 0;
        return;
    }
    if (state != scePadStateStable && state != scePadStateFindCTP1) {
        Pad_initPad(&pPort->tCon[slot]);
        return;
    }

    id = scePadInfoMode(port, slot, InfoModeCurID, 0);
    pPort->tCon[slot].sId = id;
    if (!scePadRead(port, slot, rdata)) {
        Pad_initPad(&pPort->tCon[slot]);
        return;
    }

    exid = scePadInfoMode(port, slot, InfoModeCurExID, 0);
    if (exid >= 0x100) {
        pPort->tCon[slot].sId = exid;
        if (exid == 0x300) {
            store_JogCon(&pPort->tCon[slot], rdata);
        } else if (exid == 0x100) {
            store_TuriCon(&pPort->tCon[slot], rdata);
        }
    } else {
        storeFuncTbl[id](&pPort->tCon[slot], rdata);
    }
}

/*
================
store_dummy

For kinds of controllers that don't exist
================
*/
static void store_dummy(StControler *pCon, unsigned char *buf)
{
}

/*
================
store_mouse

For the mouse: its buttons and how far it was moved
================
*/
static void store_mouse(StControler *pCon, unsigned char *buf)
{
    pCon->sPad = buf[2];
    pCon->sPad |= buf[3];
    pCon->cAna[0] = buf[4];
    pCon->cAna[1] = buf[5];
    pCon->cAna[2] = buf[6];
}

/*
================
store_negi

For the neGcon, whose twist and buttons I, II and L are analog
================
*/
static void store_negi(StControler *pCon, unsigned char *buf)
{
    int ii;

    store_degital(pCon, buf);
    for (ii = 0; ii < 4; ii++) {
        pCon->cAna[ii] = buf[ii + 4];
    }
}

/*
================
store_konami_gun

For Konami's light gun: only its buttons
================
*/
static void store_konami_gun(StControler *pCon, unsigned char *buf)
{
    store_degital(pCon, buf);
}

/*
================
store_degital

For the digital pad, and the buttons of all others. The first time it asks for analog mode, if Pad_useAnalogAuto() has switched that on, and until
the pad is in it no button counts. A button that stays down counts as pressed again after 31 reads, and then after every 5.
================
*/
static void store_degital(StControler *pCon, unsigned char *buf)
{
    StEvPress *eve;

    if (tPadConfig.auto_analog && !pCon->analog_setup) {
        eve = (StEvPress *) Event_request(sizeof(StEvPress), EvDualShockAnalogSetup1, 0x8000);
        eve->pCon = pCon;
        eve->slot = pCon->sSlot;
        eve->port = pCon->sPort;
        pCon->analog_setup = 1;
    }

    if (buf[0] == 0xFF || pCon->analog_setup != -1) {
        pCon->sTrg = 0;
        pCon->sPad = 0;
        pCon->sTrgTimer = 0;
        pCon->key_time_max = 30;
        pCon->key_time1 = 30;
    } else {
        pCon->sTrg = pCon->sPad;
        pCon->sPad = ~(buf[2] << 8 | buf[3]);
        pCon->sTrg = pCon->sPad & (pCon->sTrg ^ pCon->sPad);
        pCon->sTrgTimer = pCon->sTrg;
        if (pCon->sTrgTimer) {
            pCon->key_time1 = 30;
        } else {
            pCon->key_time1--;
            if (pCon->key_time1 < 0) {
                pCon->sTrgTimer = pCon->sPad;
                pCon->key_time1 = 4;
            }
        }
    }
}

/*
================
store_analog

For the analog joystick: buttons and sticks
================
*/
static void store_analog(StControler *pCon, unsigned char *buf)
{
    int ii;

    store_degital(pCon, buf);
    for (ii = 0; ii < 4; ii++) {
        pCon->cAna[ii] = buf[ii + 4];
    }
}

/*
================
store_namco_gun

For Namco's light gun: only its buttons
================
*/
static void store_namco_gun(StControler *pCon, unsigned char *buf)
{
    store_degital(pCon, buf);
}

/*
================
store_dualshock

For the DUALSHOCK: buttons, sticks and, if Pad_usePress() has switched that on, how hard the buttons are pressed. The first time it requests the
events that make the pad send that.
================
*/
static void store_dualshock(StControler *pCon, unsigned char *buf)
{
    int ii;
    StEvPress *eve;

    store_degital(pCon, buf);
    pCon->sId = buf[1];
    for (ii = 0; ii < 4; ii++) {
        pCon->cAna[ii] = buf[ii + 4];
    }

    if (tPadConfig.press) {
        if (!pCon->press_check) {
            eve = (StEvPress *) Event_request(sizeof(StEvPress), EvActSetup1, 0x8000);
            eve->pCon = pCon;
            eve->slot = pCon->sSlot;
            eve->port = pCon->sPort;
            pCon->press_check = 1;
        } else if (pCon->press_check == -1) {
            for (ii = 0; ii < 12; ii++) {
                pCon->ucPress[ii] = buf[ii + 8];
            }
        }
    }
}

/*
================
store_TuriCon

For the Tsuricon, a fishing rod. Four of its eight analog values don't fit into cAna[] and go into ucPress[] behind it.
================
*/
static void store_TuriCon(StControler *pCon, unsigned char *buf)
{
    int ii;

    store_degital(pCon, buf);
    for (ii = 0; ii < 8; ii++) {
        pCon->cAna[ii] = buf[ii + 4];
    }
}

/*
================
store_JogCon

For the JogCon, a pad with a dial
================
*/
static void store_JogCon(StControler *pCon, unsigned char *buf)
{
    int ii;

    store_degital(pCon, buf);
    for (ii = 0; ii < 4; ii++) {
        pCon->cAna[ii] = buf[ii + 4];
    }
}

/*
================
Pad_sel

Returns org_val, one less if a button of `down` is in pad, or one more if one of `up` is
================
*/
int Pad_sel(int pad, int up, int down, int org_val)
{
    if (pad & down) {
        org_val--;
    } else if (pad & up) {
        org_val++;
    }
    return org_val;
}

/*
================
Pad_selLR

Returns org_val, one less for left or one more for right. Behind either end it goes on at the other.
================
*/
int Pad_selLR(int pad, int org_val, int min, int max)
{
    if (pad & SCE_PADLleft) {
        org_val--;
        if (org_val < min) {
            org_val = max;
        }
    } else if (pad & SCE_PADLright) {
        org_val++;
        if (org_val > max) {
            org_val = min;
        }
    }
    return org_val;
}

/*
================
Pad_selUD

Returns org_val, one less for up or one more for down. Behind either end it goes on at the other.
================
*/
int Pad_selUD(int pad, int org_val, int min, int max)
{
    if (pad & SCE_PADLup) {
        org_val--;
        if (org_val < min) {
            org_val = max;
        }
    } else if (pad & SCE_PADLdown) {
        org_val++;
        if (org_val > max) {
            org_val = min;
        }
    }
    return org_val;
}

/*
================
Pad_selUDrev

Returns org_val, one less for down or one more for up. Behind either end it goes on at the other.
================
*/
int Pad_selUDrev(int pad, int org_val, int min, int max)
{
    if (pad & SCE_PADLdown) {
        org_val--;
        if (org_val < min) {
            org_val = max;
        }
    } else if (pad & SCE_PADLup) {
        org_val++;
        if (org_val > max) {
            org_val = min;
        }
    }
    return org_val;
}

/*
================
Pad_editRot

Turns the angle val by 0.4 degrees, down or up. It stays between -PI and PI.
================
*/
float Pad_editRot(int pad, int pad_up, int pad_down, float val)
{
    if (pad & pad_down) {
        val -= PI / 450.0f;
        if (val < -PI) {
            val += PI * 2.0f;
        }
    } else if (pad & pad_up) {
        val += PI / 450.0f;
        if (val > PI) {
            val -= PI * 2.0f;
        }
    }
    return val;
}

/*
================
Pad_edit

Returns val, less `add` if a button of pad_down is in pad, or more by it if one of pad_up is
================
*/
float Pad_edit(int pad, int pad_up, int pad_down, float val, float add)
{
    if (pad & pad_down) {
        val -= add;
    } else if (pad & pad_up) {
        val += add;
    }
    return val;
}

/*
================
Pad_editUD

Returns val, less `add` for down or more by it for up
================
*/
float Pad_editUD(int pad, float val, float add)
{
    if (pad & SCE_PADLdown) {
        val -= add;
    } else if (pad & SCE_PADLup) {
        val += add;
    }
    return val;
}

/*
================
Pad_editLR

Returns val, less `add` for left or more by it for right
================
*/
float Pad_editLR(int pad, float val, float add)
{
    if (pad & SCE_PADLleft) {
        val -= add;
    } else if (pad & SCE_PADLright) {
        val += add;
    }
    return val;
}

/*
================
Pad_LR

Returns val, less `add` for left or more by it for right
================
*/
int Pad_LR(int trg, int val, int add)
{
    if (trg & SCE_PADLleft) {
        return val - add;
    }
    if (trg & SCE_PADLright) {
        return val + add;
    }
    return val;
}

/*
================
Pad_UD

Returns val, less `add` for down or more by it for up
================
*/
int Pad_UD(int trg, int val, int add)
{
    if (trg & SCE_PADLdown) {
        return val - add;
    }
    if (trg & SCE_PADLup) {
        return val + add;
    }
    return val;
}

/*
================
Pad_getAnalogStanderd

Converts a value of cAna[] to -100 to 100. It is signed there: 0 is one end, -1 the other, and -128 the middle. 44 values on either side of that
give 0.
================
*/
int Pad_getAnalogStanderd(int val)
{
    int tmp;

    if (val >= 0) {
        if (val >= 84) {
            return 0;
        }
        tmp = val - 83;
        return tmp * 100 / 83;
    }
    if (val < -83) {
        return 0;
    }
    tmp = val + 84;
    return tmp * 100 / 83;
}

/*
================
EvDualShockAnalogSetup1

Event: asks for the analog mode of a pad until that is accepted
================
*/
static void EvDualShockAnalogSetup1(StEvPress *eve)
{
    if (scePadSetMainMode(eve->port, eve->slot, 1, 0) == 1) {
        eve->eve.exe = EvDualShockAnalogSetup2;
    }
}

/*
================
EvDualShockAnalogSetup2

Event: waits until the pad is in analog mode, and asks again if that failed
================
*/
static void EvDualShockAnalogSetup2(StEvPress *eve)
{
    if (scePadGetReqState(eve->port, eve->slot) == scePadReqStateComplete) {
        eve->pCon->analog_setup = -1;
        eve->eve.flag = 0;
    } else if (scePadGetReqState(eve->port, eve->slot) == scePadReqStateFaild) {
        eve->eve.exe = EvDualShockAnalogSetup1;
    }
}

/*
================
EvPressSetup3

Event: waits until the pad sends how hard its buttons are pressed, and asks again if that failed
================
*/
static void EvPressSetup3(StEvPress *eve)
{
    if (scePadGetReqState(eve->port, eve->slot) == scePadReqStateComplete) {
        eve->pCon->press_check = -1;
        eve->eve.flag = 0;
    } else if (scePadGetReqState(eve->port, eve->slot) == scePadReqStateFaild) {
        eve->eve.exe = EvPressSetup2;
    }
}

/*
================
EvPressSetup2

Event: asks the pad to send how hard its buttons are pressed until that is accepted
================
*/
static void EvPressSetup2(StEvPress *eve)
{
    if (scePadEnterPressMode(eve->port, eve->slot) == 1) {
        eve->eve.exe = EvPressSetup3;
    }
}

/*
================
EvPressSetup1

Event: goes on to EvPressSetup2() if the pad can tell how hard its buttons are pressed, and ends otherwise
================
*/
static void EvPressSetup1(StEvPress *eve)
{
    int ret;    // our name

    ret = scePadInfoPressMode(eve->port, eve->slot);
    if (ret == 1) {
        eve->eve.exe = EvPressSetup2;
    } else {
        eve->eve.flag = 0;
    }
}

static u_char align[6] = { 0, 1, 255, 255, 255, 255 };

/*
================
EvActSetup2

Event: waits until the motors are set up, and asks again if that failed
================
*/
static void EvActSetup2(StEvPress *eve)
{
    if (scePadGetReqState(eve->port, eve->slot) == scePadReqStateComplete) {
        eve->eve.exe = EvPressSetup1;
        eve->pCon->act_check = 1;
    } else if (scePadGetReqState(eve->port, eve->slot) == scePadReqStateFaild) {
        eve->eve.exe = EvActSetup1;
    }
}

/*
================
EvActSetup1

Event: asks the pad to take the values of the motors in the order of align[] until that is accepted
================
*/
static void EvActSetup1(StEvPress *eve)
{
    if (scePadSetActAlign(eve->port, eve->slot, align) == 1) {
        eve->eve.exe = EvActSetup2;
    }
}
