// SetAnalogDigitalMark2 (prog/5game/5ana.c, 616 bytes): 26 of 154 instructions differ: the loop, and a constant that stays in a register
/*
================
SetAnalogDigitalMark2

The same as SetAnalogDigitalMark3() with four directions of 90 degrees, only for the first pad. Writes their names on the screen.
Nothing in the game calls it.

OPEN: the loop counts from 0 to 7 with nothing in it. The compiler removes an empty one, so its body asked something of `cnt` that led to nothing: with
`if (cnt * half > quater) { }` 18 of 155 differ, but any other question does the same. The second difference: the original has -2.3561943f, the lower limit of "left",
in one register for both sticks, over the call of Fix_print(). Here it is loaded twice. Tried: the limits as numbers, with `half` and `quater`, as their sum,
their negative sum, multiples of each, and twelve bodies of the loop.
================
*/
unsigned long SetAnalogDigitalMark2(StAnalog *pAnalog)
{
    float half;
    float quater;
    char *string;
    int cnt;

    if (pAnalog->portID != 0) {
        pAnalog->anaKey = 0;
        return 0;
    }
    half = PI / 2.0f;
    quater = PI / 4.0f;
    for (cnt = 0; cnt < 8; cnt++) {
    }
    string = "none";
    if (pAnalog->lang > -half - quater && pAnalog->lang < -half + quater) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGLEFT;
        string = "left";
    } else if (pAnalog->lang > half - quater && pAnalog->lang < half + quater) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGRIGHT;
        string = "right";
    } else if (pAnalog->lang > -half / 2.0f && pAnalog->lang < half / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGDOWN;
        string = "down";
    } else if (pAnalog->lang < PI + quater) {
        pAnalog->anaKey |= 1 << EnSP_LANALOGUP;
        string = "up";
    }
    Fix_print(0, 0, string);

    string = "none";
    if (pAnalog->rang > -half - quater && pAnalog->rang < -half + quater) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGLEFT;
        string = "left";
    } else if (pAnalog->rang > half - quater && pAnalog->rang < half + quater) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGRIGHT;
        string = "right";
    } else if (pAnalog->rang > -half / 2.0f && pAnalog->rang < half / 2.0f) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGDOWN;
        string = "down";
    } else if (pAnalog->rang < PI + quater) {
        pAnalog->anaKey |= 1 << EnSP_RANALOGUP;
        string = "up";
    }
    Fix_print(40, 0, string);
    if (quater < half || quater < 0.0f) {
        Fix_print(0, 0, "down");
    }
    return pAnalog->anaKey;
}
