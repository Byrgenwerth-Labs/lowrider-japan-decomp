// GetPointRearPaint (prog/1test/1parts.c, 52 bytes): 11 of 13 instructions differ
//
// The same as GetPointFrontPaint, see there.
/*
================
GetPointRearPaint

Returns the points for the picture on the rear
================
*/
static int GetPointRearPaint(int Kind)
{
    int nn;

    nn = tTitleSaveGame.tune_status.paint[2];
    return PT_FR_PAINT[nn < sizeof(PT_FR_PAINT) / sizeof(PT_FR_PAINT[0]) ? nn : sizeof(PT_FR_PAINT) / sizeof(PT_FR_PAINT[0]) - 1][Kind];
}
