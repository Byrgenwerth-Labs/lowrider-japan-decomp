// 5ana.c -- the two sticks of a pad, read as eight directions
//
// `anaKey` of a StAnalog has a bit for each direction: 1 << EnSP_LANALOGUP and what follows it (`_script_part_key`, include/types.h). `lang` and `rang` are the
// directions of the sticks as angles: 0 is down, PI / 2 right, -PI / 2 left.

#include "common.h"

static void ViewAnalogStatus(int posx, int posy, StAnalog *pAnalog);
static StAnalog tAnalog[4];

/*
================
SetAnalogDigitalMark3

Writes the directions of both sticks as buttons into `anaKey`: a stick is always in one of eight directions of 45 degrees, also when nobody touches it.
Returns `anaKey`.
================
*/
unsigned long SetAnalogDigitalMark3(StAnalog *pAnalog)
{
    float half = PI / 2.0f;    // our name: SetAnalogDigitalMark2() has it
    float quater = PI / 4.0f;    // our name, like the first

    if (pAnalog->lang > -half - quater / 2.0f && pAnalog->lang < -half + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGLEFT;
    } else if (pAnalog->lang > half - quater / 2.0f && pAnalog->lang < half + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGRIGHT;
    } else if (pAnalog->lang > -quater / 2.0f && pAnalog->lang < quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGDOWN;
    } else if (pAnalog->lang > -quater - quater / 2.0f && pAnalog->lang < -quater + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGDOWN | 1 << EnSP_LANALOGLEFT;
    } else if (pAnalog->lang > quater - quater / 2.0f && pAnalog->lang < quater + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGDOWN | 1 << EnSP_LANALOGRIGHT;
    } else if (pAnalog->lang > -quater * 3.0f - quater / 2.0f && pAnalog->lang < -quater * 3.0f + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGUP | 1 << EnSP_LANALOGLEFT;
    } else if (pAnalog->lang > quater * 3.0f - quater / 2.0f && pAnalog->lang < quater * 3.0f + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGUP | 1 << EnSP_LANALOGRIGHT;
    } else if (pAnalog->lang < PI + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGUP;
    }
    if (pAnalog->rang > -half - quater / 2.0f && pAnalog->rang < -half + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGLEFT;
    } else if (pAnalog->rang > half - quater / 2.0f && pAnalog->rang < half + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGRIGHT;
    } else if (pAnalog->rang > -quater / 2.0f && pAnalog->rang < quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGDOWN;
    } else if (pAnalog->rang > -quater - quater / 2.0f && pAnalog->rang < -quater + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGLEFT;
    } else if (pAnalog->rang > quater - quater / 2.0f && pAnalog->rang < quater + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGDOWN | 1 << EnSP_RANALOGRIGHT;
    } else if (pAnalog->rang > -quater * 3.0f - quater / 2.0f && pAnalog->rang < -quater * 3.0f + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGLEFT;
    } else if (pAnalog->rang > quater * 3.0f - quater / 2.0f && pAnalog->rang < quater * 3.0f + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGUP | 1 << EnSP_RANALOGRIGHT;
    } else if (pAnalog->rang < PI + quater / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGUP;
    }
    return pAnalog->anaKey;
}

/*
================
SetAnalogDigitalMark

The same as SetAnalogDigitalMark3(), but each axis of a stick counts for itself, and only when it is pushed more than 45 of 100 parts.
Nothing in the game calls it.
================
*/
unsigned long SetAnalogDigitalMark(StAnalog *pAnalog)
{
    if (pAnalog->ly < -45 || pAnalog->ly > 45) {
        if (pAnalog->ly < -45) {
            pAnalog->anaKey |= 1 << EnSP_LANALOGUP;
        } else if (pAnalog->ly > 45) {
            pAnalog->anaKey |= 1 << EnSP_LANALOGDOWN;
        }
    }
    if (pAnalog->lx < -45 || pAnalog->lx > 45) {
        if (pAnalog->lx < -45) {
            pAnalog->anaKey |= 1 << EnSP_LANALOGLEFT;
        } else if (pAnalog->lx > 45) {
            pAnalog->anaKey |= 1 << EnSP_LANALOGRIGHT;
        }
    }
    if (pAnalog->ry < -45 || pAnalog->ry > 45) {
        if (pAnalog->ry < -45) {
            pAnalog->anaKey |= 1 << EnSP_RANALOGUP;
        } else if (pAnalog->ry > 45) {
            pAnalog->anaKey |= 1 << EnSP_RANALOGDOWN;
        }
    }
    if (pAnalog->rx < -45 || pAnalog->rx > 45) {
        if (pAnalog->rx < -45) {
            pAnalog->anaKey |= 1 << EnSP_RANALOGLEFT;
        } else if (pAnalog->rx > 45) {
            pAnalog->anaKey |= 1 << EnSP_RANALOGRIGHT;
        }
    }
    return pAnalog->anaKey;
}

/*
================
ViewAnalogStatus

Makes the names of the directions of both sticks, which were surely shown once. Now it does nothing that anybody sees.
================
*/
static void ViewAnalogStatus(int posx, int posy, StAnalog *pAnalog)
{
    char string[128];

    memset(string, 0, sizeof(string));
    if (pAnalog->anaKey & 1 << EnSP_LANALOGUP) {
        memcpy(string, "UP", 2);
    } else if (pAnalog->anaKey & 1 << EnSP_LANALOGDOWN) {
        memcpy(string, "DOWN", 4);
    } else {
        memcpy(string, "NEUTRAL", 7);
    }

    memset(string, 0, sizeof(string));
    if (pAnalog->anaKey & 1 << EnSP_LANALOGLEFT) {
        memcpy(string, "LEFT", 4);
    } else if (pAnalog->anaKey & 1 << EnSP_LANALOGRIGHT) {
        memcpy(string, "RIGHT", 5);
    } else {
        memcpy(string, "NEUTRAL", 7);
    }

    memset(string, 0, sizeof(string));
    if (pAnalog->anaKey & 1 << EnSP_RANALOGUP) {
        memcpy(string, "UP", 2);
    } else if (pAnalog->anaKey & 1 << EnSP_RANALOGDOWN) {
        memcpy(string, "DOWN", 4);
    } else {
        memcpy(string, "NEUTRAL", 7);
    }

    memset(string, 0, sizeof(string));
    if (pAnalog->anaKey & 1 << EnSP_RANALOGRIGHT) {    // BUG: LEFT was meant
        memcpy(string, "LEFT", 4);
    } else if (pAnalog->anaKey & 1 << EnSP_RANALOGRIGHT) {    // guess: the same arm as for the left stick. The test in front of it makes it vain
        memcpy(string, "RIGHT", 5);
    } else {
        memcpy(string, "NEUTRAL", 7);
    }
}

/*
================
GetAnalog_PressKey

The directions into which the sticks of a pad point, as bits (1 << EnSP_LANALOGUP ...)
================
*/
unsigned long GetAnalog_PressKey(int number)
{
    return tAnalog[number].anaKey;
}

/*
================
GetAnalog_Pad

Reads the sticks of a pad. GetAnalog_PressKey() and GetAnalog_Data() have the result.
================
*/
void GetAnalog_Pad(int padID)
{
    StAnalog *pAnalog = &tAnalog[padID];
    int offset;

    pAnalog->portID = padID;
    pAnalog->lx = Pad_getAnalogStanderd(tPort[padID].tCon[0].cAna[2]);
    pAnalog->ly = Pad_getAnalogStanderd(tPort[padID].tCon[0].cAna[3]);
    pAnalog->rx = Pad_getAnalogStanderd(tPort[padID].tCon[0].cAna[0]);
    pAnalog->ry = Pad_getAnalogStanderd(tPort[padID].tCon[0].cAna[1]);
    pAnalog->lang = atan2f(pAnalog->lx, pAnalog->ly);
    pAnalog->rang = atan2f(pAnalog->rx, pAnalog->ry);
    pAnalog->anaKey = 0;
    SetAnalogDigitalMark3(pAnalog);
    offset = 100;
    if (padID == 0) {
        offset = -200;
    }
    ViewAnalogStatus(offset, 0, pAnalog);
}

/*
================
GetAnalog_Data

Where the sticks of a pad are
================
*/
StAnalog *GetAnalog_Data(int padID)
{
    return &tAnalog[padID];
}
